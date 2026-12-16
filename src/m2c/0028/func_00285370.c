#include "common.h"

typedef struct { s32 a, b, c; } Head;
typedef struct { u8 pad[0x28]; void *handle; } Context;

extern Head D_007726B8;
extern s32 D_007726BC;
extern s8 D_0072D4A8;
extern Context *D_00649434;

void func_00284140(s64, s64);
u32 func_003B7820(void *);
u64 *func_00283F54(void *);
s32 func_003B7840(void *, s32);

s32 func_00285370(void)
{
    void *handle;
    u64 *end;
    if (!D_0072D4A8) {
        s32 one = 1, empty = -1;
        D_007726B8.c = -1;
        /* matching device: preserve guard initialization order. */
        __asm__ volatile("" : "+r"(empty) : "m"(D_007726B8.c));
        D_007726B8.a = empty;
        D_007726BC = 0;
        D_0072D4A8 = one;
    }
    D_007726B8.a = 0;
    func_00284140(6, -10);
    handle = D_00649434->handle;
    end = func_00283F54((void *)func_003B7820(handle));
    return func_003B7840(handle, (s32)end);
}
