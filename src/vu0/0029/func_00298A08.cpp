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
void func_001F0268(s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, v4si);
#else
void func_001E7614(s32, v4si, u8);
#endif
void func_001E7464(s32, int);
void func_001E744C(s32, int);
s32 func_001E8BE8(const char *, const char *, const Key *);
int sprintf(char *, const char *, ...);
extern char D_006F0AF0[];
extern char D_006F0E28[];

void func_00298A08(u8 *self) {
    char name[96];
    Key k1;
    if (func_0037052C(AT(s32, 0x130)) & 0xFF)
        func_001F0268(func_003704E8(AT(s32, 0x130)));
    sprintf(name, D_006F0E28, AT(int, 8));
    k1 = AT(Key, 0x110);
    AT(s32, 0x130) = func_001E8BE8(D_006F0AF0, name, &k1);
#ifdef VERSION_SCPS_15096
    func_001E7614(func_003704E8(AT(s32, 0x130)), Vec4(400, 32, 1, 1));
#else
    func_001E7614(func_003704E8(AT(s32, 0x130)), Vec4(32, 32, 1, 1), 0);
#endif
#ifdef VERSION_SCPS_15096
    func_001E7464(func_003704E8(AT(s32, 0x130)), 1);
#else
    func_001E7464(func_003704E8(AT(s32, 0x130)), 0);
#endif
    func_001E744C(func_003704E8(AT(s32, 0x130)), 1);
}
}
