// GZDeflator::GZDeflator(const void*, unsigned int, int) (name from the game's __PRETTY_FUNCTION__ string at
// 0x00715490). Compresses data into the format the game's gzinf code reads: a 4-byte size followed by a raw
// deflate stream (window bits -15). Both constructor copies (C2 0x0036C540, C1 0x0036C630) come from this file.
// Member names are guesses.
#include "common.h"

// zlib 1.2.1's z_stream, as zlib.h declares it (uLong is 64 bits with EE GCC 3.2)
typedef void *(*alloc_func)(void *opaque, unsigned int items, unsigned int size);
typedef void (*free_func)(void *opaque, void *address);
typedef struct z_stream_s {
    unsigned char *next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char *next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char *msg;
    struct internal_state *state;
    alloc_func zalloc;
    free_func zfree;
    void *opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
} z_stream;
#define Z_OK 0
#define Z_STREAM_END 1
#define Z_FINISH 4
#define Z_DEFLATED 8
#define Z_DEFAULT_STRATEGY 0
#define MAX_WBITS 15

extern "C" {
int deflateInit2_(z_stream *strm, int level, int method, int windowBits, int memLevel, int strategy,
                  const char *version, int stream_size);
int deflate(z_stream *strm, int flush);
int deflateEnd(z_stream *strm);
// The game's allocator: (size, tag, __PRETTY_FUNCTION__) and free.
void *func_0036EDAC(unsigned int size, const char *tag, const char *func);
void func_0036EDE8(void *p);
}

extern const char D_00715480[]; // "gzdef buffer"
extern const char D_00715490[]; // "GZDeflator::GZDeflator(const void*, unsigned int, int)"
extern const char D_007154C8[]; // ZLIB_VERSION

// zalloc/zfree of the stream (func_0036C500 "void* <unnamed>::_malloc(void*, unsigned int, unsigned int)" and
// func_0036C528), matched separately
extern "C" void *func_0036C500(void *opaque, unsigned int items, unsigned int size);
extern "C" void func_0036C528(void *opaque, void *p);

class GZDeflator {
public:
    GZDeflator(const void *src, unsigned int size, int level);

    void *m_data;
    int m_size; // of m_data; unset if compression failed
};

GZDeflator::GZDeflator(const void *src, unsigned int size, int level)
{
    u32 *data = (u32 *)func_0036EDAC(size + 4, D_00715480, D_00715490);
    *data = size;
    z_stream z;
    z.zalloc = func_0036C500;
    z.zfree = func_0036C528;
    z.next_in = (unsigned char *)src;
    z.avail_in = size;
    z.next_out = (unsigned char *)(data + 1);
    z.avail_out = size;
    m_data = data;
    int ret = deflateInit2_(&z, level, Z_DEFLATED, -MAX_WBITS, 8, Z_DEFAULT_STRATEGY, D_007154C8, sizeof(z_stream));
    if (ret == Z_OK) {
        ret = deflate(&z, Z_FINISH);
        if (ret == Z_OK || ret == Z_STREAM_END) {
            m_size = z.total_out + 4;
            deflateEnd(&z);
        }
    }
}
