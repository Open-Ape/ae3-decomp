#include "common.h"

typedef struct ZStream {
    u8 *next_in;
    u32 avail_in;
    unsigned long total_in;
    u8 *next_out;
    u32 avail_out;
    unsigned long total_out;
    char *msg;
    void *state;
    void *zalloc;
    void *zfree;
    void *opaque;
    s32 data_type;
    unsigned long adler;
    unsigned long reserved;
} ZStream;

extern void *func_0036C778(void *opaque, u32 items, u32 size);
extern void func_0036C7C8(void *opaque, void *address);
extern s32 func_003D15C8(ZStream *strm, s32 windowBits, const char *version, s32 size);
extern char D_00715560[];
extern char D_00715568[];
extern char *D_00698218;

s32 func_0036C9FC(ZStream *strm, u8 *buf, s32 srclen, s32 buflen)
{
    s32 rest;
    s32 off;
    s32 i;
    u8 *src;
    u8 *dst;
    u8 *out;

    strm->zalloc = func_0036C778;
    strm->zfree = func_0036C7C8;
    strm->next_in = buf + 4;
    strm->avail_in = srclen - 4;
    if (func_003D15C8(strm, -15, D_00715560, 0x48) != 0) {
        D_00698218 = D_00715568;
        return -1;
    }
    out = buf;
    rest = srclen - (s32)strm->total_in - 4;
    off = buflen - rest;
    src = buf + (s32)(strm->total_in + 4);
    dst = out + off;
    for (i = rest - 1; i >= 0; i--) {
        dst[i] = src[i];
    }
    strm->next_in = out + off;
    strm->avail_in = rest;
    strm->next_out = out;
    strm->avail_out = off;
    return rest;
}
