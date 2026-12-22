#include "common.h"

typedef struct { s128 a, b; } Key;
#define AT(t, o) (*(t *)(self + (o)))

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern "C" {
s32 func_0037052C(s32);
s32 func_003704E8(s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, v4si);
#else
void func_001E7614(s32, v4si, u8);
#endif
void func_001E45B8(s32, int);
void func_001E611C(s32);
void func_001E48FC(s32, Key *);
void func_0035AB88(Key *, const char *);
s32 func_001E8BE8(const char *, const char *, const Key *);
char *strncpy(char *, const char *, unsigned);
extern char D_0071D280[];

void func_00387FA0(u8 *self, const char *group, const char *text) {
    Key keys[2];
    s32 object;
    if (!(func_0037052C(AT(s32, 0x18)) & 0xFF)) {
        func_0035AB88(&keys[1], D_0071D280);
        AT(s32, 0x18) = func_001E8BE8(group, text, &keys[1]);
        object = func_003704E8(AT(s32, 0x18));
        func_0035AB88(&keys[1], D_0071D280);
        func_001E48FC(object, &keys[1]);
#ifdef VERSION_SCPS_15096
        func_001E7614(func_003704E8(AT(s32, 0x18)), Vec4(42, 300, 1, 1));
#else
        func_001E7614(func_003704E8(AT(s32, 0x18)), Vec4(42, 300, 1, 1), 0);
#endif
        func_001E45B8(func_003704E8(AT(s32, 0x18)), 1);
#ifndef VERSION_SCPS_15096
        func_001E611C(func_003704E8(AT(s32, 0x18)));
#endif
    } else {
        strncpy((char *)self + AT(s32,0x9C)*64 + 0x5C, group, 32);
        strncpy((char *)self + AT(s32,0x9C)*64 + 0x7C, text, 32);
        AT(s32,0x9C)++;
    }
}
}
