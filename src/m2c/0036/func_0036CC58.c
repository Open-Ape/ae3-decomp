#include "common.h"

typedef struct {
    u8 data[0x50];
} Ctx_36CC58;

s32 func_0036C8EC(void *src, u32 size, void *out, void *out2);
s32 func_0036C9FC(void *, u8 *, s32, s32);
s32 func_0036CB04(Ctx_36CC58 *ctx, void *out);
s32 func_0036CB84(Ctx_36CC58 *ctx, void *out);

void func_0036CC58(void *src, u32 size, void *out)
{
    Ctx_36CC58 ctx;

    if (size <= 0x40000) {
        func_0036C8EC(src, size, out, out);
    } else {
        func_0036C9FC(&ctx, src, size, out);
        func_0036CB04(&ctx, out);
        func_0036CB84(&ctx, out);
    }
}
