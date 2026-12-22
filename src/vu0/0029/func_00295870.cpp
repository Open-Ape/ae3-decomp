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
void func_001E45A0(s32, int);
u8 func_001E7470(void *);
void func_001E71C0(s32);
s32 func_001E8BE8(const char *, const char *, const Key *);
int sprintf(char *, const char *, ...);
extern char D_006F0AE8[];
extern char D_006F0AF0[];
extern char D_006F0C00[];
extern char D_006F0C10[];

void func_00295870(u8 *self) {
    char name[128];
    Key k2, k1;
    if (func_0037052C(AT(s32, 0x140)) & 0xFF)
        func_001F0268(func_003704E8(AT(s32, 0x140)));
    if (func_0037052C(AT(s32, 0x144)) & 0xFF)
        func_001F0268(func_003704E8(AT(s32, 0x144)));
    sprintf(name, D_006F0AE8, self + 0x18, AT(int, 0x14) + 1);
    k1 = AT(Key, 0xe0);
    AT(s32, 0x140) = func_001E8BE8(D_006F0AF0, name, &k1);
#ifdef VERSION_SCPS_15096
    func_001E7614(func_003704E8(AT(s32, 0x140)), Vec4(256, 32, 1, 1));
#else
    func_001E7614(func_003704E8(AT(s32, 0x140)), Vec4(256, 32, 1, 1), 0);
#endif
    func_001E7464(func_003704E8(AT(s32, 0x140)), 1);
    func_001E744C(func_003704E8(AT(s32, 0x140)), 1);
    if (AT(int, 0x160) > 0)
        sprintf(name, D_006F0C00, self + 0x18, AT(int, 0x14) + 1, AT(int, 0x160));
    else
        sprintf(name, D_006F0C10, self + 0x18, AT(int, 0x14) + 1);
    k2 = AT(Key, 0x100);
    AT(s32, 0x144) = func_001E8BE8(D_006F0AF0, name, &k2);
#ifdef VERSION_SCPS_15096
    func_001E7614(func_003704E8(AT(s32, 0x144)), Vec4(72, 80, 1, 1));
#else
    func_001E7614(func_003704E8(AT(s32, 0x144)), Vec4(72, 80, 1, 1), 0);
#endif
    func_001E45A0(func_003704E8(AT(s32, 0x144)), 0);
    func_001E7470((void *)func_003704E8(AT(s32, 0x144)));
    func_001E71C0(func_003704E8(AT(s32, 0x144)));
}
}
