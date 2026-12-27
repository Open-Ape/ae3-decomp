/*
 * Unpacks files with zlib 1.2.1 (see the header). The names in the unnamed namespace are original where it says so; the
 * labels behind them are for the tools.
 */
#include "game/system/gz_inflate.h"
#include "game/system/dlmalloc_heap.h"
#include "game/system/memory_manager.h"
#include "game/system/zlib_stream.h"

/* zlib's window: the last 32 KB of its output. */
#define WINDOW_BYTES 0x8000
/* Up to this size the packed data is copied before it is unpacked over itself. */
#define SMALL 0x40000

extern "C" {
/* A length that is not the type of the C library keeps the compiler from copying in place. */
void *memcpy(void *to, const void *from, s32 bytes);

extern const char *gzinf_error;     /* what went wrong last; nothing reads it */
extern void *gzinf_window;          /* the window of the running inflate, 0 if there is none */
}

namespace {
void *_malloc(void *opaque, unsigned int items, unsigned int size) asm("gzinf_malloc");
void _free(void *opaque, void *address) asm("gzinf_free");
s32 unpack(u8 *packed, s32 packedSize, u8 *unpacked, s32 unpackedSize) asm("gzinf_unpackTo");
bool overwrite_once(void *data, unsigned int packedSize, unsigned int unpackedSize) asm("gzinf_overwriteOnce");
s32 overwrite_begin(z_stream *stream, u8 *data, s32 packedSize, s32 unpackedSize) asm("gzinf_overwriteBegin");
s32 overwrite_continue(z_stream *stream, u32 unpackedSize) asm("gzinf_overwriteContinue");
bool overwrite_finish(z_stream *stream, int unpackedSize) asm("gzinf_overwriteFinish");

/* zlib's memory. Its window comes from the memory manager, the small rest from malloc. (Original name.) */
void *_malloc(void *, unsigned int items, unsigned int size)
{
    u32 bytes = items * size;

    if (bytes != WINDOW_BYTES)
        return malloc(bytes);
    gzinf_window = MemoryManager_allocate(WINDOW_BYTES, "gzinf buffer", __PRETTY_FUNCTION__);
    return gzinf_window;
}

void _free(void *, void *address)
{
    if (address == gzinf_window) {
        MemoryManager_free(address);
        gzinf_window = 0;
        return;
    }
    free(address);
}

/* Unpacks to another place, all at once. */
s32 unpack(u8 *packed, s32 packedSize, u8 *unpacked, s32 unpackedSize)
{
    z_stream stream;
    s32 result;

    if (unpacked < packed ? packed < unpacked + unpackedSize : unpacked < packed + packedSize) {
        gzinf_error = "入出力領域が重なっている";   /* the two places overlap */
        return 0;
    }
    stream.zalloc = _malloc;
    stream.next_in = packed + 4;
    stream.avail_in = packedSize - 4;
    stream.zfree = _free;
    stream.next_out = unpacked;
    stream.avail_out = unpackedSize;
    if (inflateInit2_(&stream, -MAX_WBITS, ZLIB_VERSION, sizeof(z_stream)) != Z_OK) {
        gzinf_error = "初期化に失敗";              /* zlib cannot begin */
        return 0;
    }
    result = inflate(&stream, Z_FINISH);
    if (result != Z_OK && result != Z_STREAM_END) {
        gzinf_error = "展開に失敗";                /* unpacking has failed */
        result = 0;
    } else {
        inflateEnd(&stream);
        result = 1;
    }
    return result;
}

/* A small file: copies the packed data to memory of its own and unpacks it from there. (Original name.) */
bool overwrite_once(void *data, unsigned int packedSize, unsigned int unpackedSize)
{
    z_stream stream;
    s32 result;
    u8 *copy = (u8 *)MemoryManager_allocate(packedSize, "gzinf", __PRETTY_FUNCTION__);
    memcpy(copy, data, packedSize);
    stream.avail_in = packedSize - 4;
    stream.zalloc = _malloc;
    stream.next_in = copy + 4;
    stream.next_out = (u8 *)data;
    stream.avail_out = unpackedSize;
    stream.zfree = _free;
    result = inflateInit2_(&stream, -MAX_WBITS, ZLIB_VERSION, sizeof(z_stream));
    if (result != Z_OK) {
        gzinf_error = "初期化に失敗";
        MemoryManager_free(copy);
        return false;
    }
    result = inflate(&stream, Z_FINISH);
    if ((u32)result > Z_STREAM_END) {
        gzinf_error = "展開に失敗";
        MemoryManager_free(copy);
        return false;
    }
    inflateEnd(&stream);
    MemoryManager_free(copy);
    return true;
}

/*
 * A large file, in three steps: moves the packed data to the end of the room for the unpacked data ... Returns the
 * number of bytes that it has moved, or -1 for an error.
 */
s32 overwrite_begin(z_stream *stream, u8 *data, s32 packedSize, s32 unpackedSize)
{
    stream->zalloc = _malloc;
    stream->zfree = _free;
    stream->next_in = data + 4;
    stream->avail_in = packedSize - 4;
    if (inflateInit2_(stream, -MAX_WBITS, ZLIB_VERSION, sizeof(z_stream)) != Z_OK) {
        gzinf_error = "初期化に失敗";
        return -1;
    }
    u8 *room = data;
    s32 rest = packedSize - (s32)stream->total_in - 4;
    s32 offset = unpackedSize - rest;
    u8 *from = data + (s32)(stream->total_in + 4);
    u8 *to = room + offset;
    for (s32 i = rest - 1; i >= 0; i--)
        to[i] = from[i];
    stream->next_in = room + offset;
    stream->avail_in = rest;
    stream->next_out = room;
    stream->avail_out = offset;
    return rest;
}

/* ... unpacks from there again and again, each time up to where the packed data begins that is still needed, until less than
 * 256 KB of it are left ... */
s32 overwrite_continue(z_stream *stream, u32 unpackedSize)
{
    for (;;) {
        stream->avail_out = unpackedSize - (u32)stream->total_out - stream->avail_in;
        if (stream->avail_in >= SMALL) {
            if (inflate(stream, Z_SYNC_FLUSH) != Z_OK)
                break;
        } else {
            return 1;
        }
    }
    gzinf_error = "展開に失敗";
    return 0;
}

/* ... and copies this rest to memory of its own to unpack it as well. (Original name.) */
bool overwrite_finish(z_stream *stream, int unpackedSize)
{
    u8 *copy = (u8 *)MemoryManager_allocate(stream->avail_in, "gzinf", __PRETTY_FUNCTION__);
    memcpy(copy, stream->next_in, stream->avail_in);
    stream->next_in = copy;
    stream->avail_out = unpackedSize - (u32)stream->total_out;
    if ((u32)inflate(stream, Z_SYNC_FLUSH) > Z_STREAM_END) {
        gzinf_error = "展開に失敗";
        MemoryManager_free(copy);
        return false;
    }
    inflateEnd(stream);
    MemoryManager_free(copy);
    return true;
}
}

extern "C" {
s32 gzinf_getUnpackedSize(const s32 *packed)
{
    return *packed;
}

s32 gzinf_unpack(u8 *packed, s32 packedSize, u8 *unpacked, s32 unpackedSize)
{
    return unpack(packed, packedSize, unpacked, unpackedSize);
}

void gzinf_unpackInPlace(u8 *data, u32 packedSize, u32 unpackedSize)
{
    z_stream stream;

    if (packedSize <= SMALL) {
        overwrite_once(data, packedSize, unpackedSize);
    } else {
        overwrite_begin(&stream, data, packedSize, unpackedSize);
        overwrite_continue(&stream, unpackedSize);
        overwrite_finish(&stream, unpackedSize);
    }
}
}
