/*
 * Packs data with zlib 1.2.1 (see the header).
 */
#include "game/system/gz_deflate.h"
#include "game/system/memory_manager.h"
#include "game/system/zlib_stream.h"

/* What zlib takes its memory from. The names of the namespace and of _malloc are original; the labels are for the tools. */
namespace {
void *_malloc(void *opaque, unsigned int items, unsigned int size) asm("gzdef_malloc");
void _free(void *opaque, void *address) asm("gzdef_free");

void *_malloc(void *, unsigned int items, unsigned int size)
{
    return MemoryManager_allocate(items * size, "gzdef buffer", __PRETTY_FUNCTION__);
}

void _free(void *, void *address)
{
    MemoryManager_free(address);
}
}

/* The packed data gets as much room as the unpacked data. If it does not fit, deflate stops with Z_OK, and the result is
 * cut off: that is not noticed. */
GZDeflator::GZDeflator(const void *source, unsigned int size, int level)
{
    u32 *packed = (u32 *)MemoryManager_allocate(size + 4, "gzdef buffer", __PRETTY_FUNCTION__);
    *packed = size;
    z_stream stream;
    stream.zalloc = _malloc;
    stream.zfree = _free;
    stream.next_in = (unsigned char *)source;
    stream.avail_in = size;
    stream.next_out = (unsigned char *)(packed + 1);
    stream.avail_out = size;
    data = packed;
    int result = deflateInit2_(&stream, level, Z_DEFLATED, -MAX_WBITS, 8, Z_DEFAULT_STRATEGY, ZLIB_VERSION, sizeof(z_stream));
    if (result == Z_OK) {
        result = deflate(&stream, Z_FINISH);
        if (result == Z_OK || result == Z_STREAM_END) {
            this->size = stream.total_out + 4;
            deflateEnd(&stream);
        }
    }
}

GZDeflator::~GZDeflator()
{
    if (data != 0)
        MemoryManager_free(data);
}
