#include "common.h"

/* Key layout inferred from the packet lookup in func_00274328. */
typedef struct {
    f32 f;
    u32 *data;
    u32 count;
    u32 rest[3];
} Key;

s32 func_002538E8(void);
s32 func_00254D28(s32);
u64 *func_00273BF8(u64 *, s32, u64, u64);
u64 *func_002740E4(u64 *, u64, u64, u64, u64, u32 *);
s64 func_00283F24(void);
s64 func_00283F34(void);
void func_003AFC08(Key *);
s32 func_003B76D0(void *, void *);
u32 func_003B7740(void *, f32);
void func_003B7798(void *, s32);
void *func_003B7A00(void *, Key *);

extern u8 *D_00649434;
extern const char D_006ED740[];
extern u32 D_006ED730[];
s32 *func_0028A31C(void);
s32 func_0028A508(s32 *, const char *);
u64 *func_00274014(u64 *, u32 *);

void func_002725A8(void)
{
    /* matching device: align the lookup key with the stack slot used by the packet builder. */
    Key key __attribute__((aligned(16)));
    u32 item;
    /* matching device: keep the 32-bit width in s5 until the packet loop. */
    register s32 width asm("s5") = func_002538E8();
    /* matching device: retain the width before loading the packet table. */
    asm("" : "+r"(width));
    void *table = *(void **)(D_00649434 + 44);
    u32 *pixels = (u32 *)func_00254D28(1024);
    s32 i = 0;
    u32 *dst = pixels;
    u64 *p;

    for (; i < 256; ++i)
        *dst++ = i | ((i << 16) | (i << 8)) | 0x80000000;

    s32 j = 0;
    func_003AFC08(&key);
    item = func_0028A508(func_0028A31C(), D_006ED740);
    key.f = 100000.0f;
    key.data = &item;
    key.count = 1;
    func_003B76D0(table, func_003B7A00(table, &key));
    p = func_00274014((u64 *)func_003B7740(table, 0.0f), pixels);
    /* matching device: keep the packet cursor in s1 while the width is widened. */
    asm("" : "+r"(p));
    for (; j < 3; ++j) {
        u64 src = func_00283F24();
        p = func_00273BF8(p, j, src, func_00283F34());
        p = func_002740E4(p, (u32)width, 0x31001,
                         j == 0 ? 0x28 : 0x8000000068ULL, (s32)D_006ED730[j], 0);
    }
    p = func_00273BF8(p, 0, (u32)width, func_00283F34());
    func_003B7798(table, (s32)p);
}
