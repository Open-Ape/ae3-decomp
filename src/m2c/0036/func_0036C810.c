#include "common.h"

typedef struct {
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
} z_stream;

extern char *D_00698218;
extern char D_00715538[];
extern char D_00715560[];
extern char D_00715568[];
extern char D_00715580[];
void *func_0036C778(void *opaque, u32 items, u32 size);
void func_0036C7C8(void *, void *);
s32 func_003D15C8(z_stream *, s32, const char *, s32);
s32 inflate(z_stream *, s32);
s32 func_003D2F78(z_stream *);

s32 func_0036C810(u8 *src, s32 srclen, u8 *dst, s32 dstlen) {
    z_stream s;
    s32 err;

    if (dst < src ? src < dst + dstlen : dst < src + srclen) {
        D_00698218 = D_00715538;
        return 0;
    }
    s.zalloc = func_0036C778;
    s.next_in = src + 4;
    s.avail_in = srclen - 4;
    s.zfree = func_0036C7C8;
    s.next_out = dst;
    s.avail_out = dstlen;
    if (func_003D15C8(&s, -15, D_00715560, sizeof(z_stream)) != 0) {
        D_00698218 = D_00715568;
        return 0;
    }
    err = inflate(&s, 4);
    if (err != 0 && err != 1) {
        D_00698218 = D_00715580;
        err = 0;
    } else {
        func_003D2F78(&s);
        err = 1;
    }
    return err;
}
