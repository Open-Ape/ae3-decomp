#include "common.h"

typedef struct { s128 a, b; } Key;
#define AT(t, o) (*(t *)(self + (o)))

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: keep Z and W packed ahead of the XY constants */
    v4si xy;
    s128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, xy);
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
void func_0035AB88(Key *, const char *);
s32 func_001E8BE8(const char *, const char *, const Key *);
int sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
extern int D_00649910;
extern char D_006F0AF0[];
extern char D_006F0B00[];
extern char D_006F0EC8[];
extern char D_006F0ED0[];

void func_0029A2B8(u8 *self) {
    char name[64];
    Key k2, k1;
    int index;
    if (func_0037052C(AT(s32, 0x130)) & 0xFF)
        func_001F0268(func_003704E8(AT(s32, 0x130)));
    if (func_0037052C(AT(s32, 0x134)) & 0xFF)
        func_001F0268(func_003704E8(AT(s32, 0x134)));
    index = AT(int, 8);
    if (D_00649910 == 1) {
        if (!index) index = 1;
        else if (index == 1) index = 0;
    }
    sprintf(name, D_006F0EC8, index);
    k1 = AT(Key, 0x110);
    AT(s32, 0x130) = func_001E8BE8(D_006F0AF0, name, &k1);
#ifdef VERSION_SCPS_15096
    func_001E7614(func_003704E8(AT(s32, 0x130)), Vec4(256, 32, 1, 1));
#else
    func_001E7614(func_003704E8(AT(s32, 0x130)), Vec4(256, 32, 1, 1), 0);
#endif
    func_001E7464(func_003704E8(AT(s32, 0x130)), 1);
    func_001E744C(func_003704E8(AT(s32, 0x130)), 1);
    strcat(name, D_006F0B00);
    func_0035AB88(&k2, D_006F0ED0);
    AT(s32, 0x134) = func_001E8BE8(D_006F0AF0, name, &k2);
#ifdef VERSION_SCPS_15096
    func_001E7614(func_003704E8(AT(s32, 0x134)), Vec4(64, 280, 1, 1));
#else
    func_001E7614(func_003704E8(AT(s32, 0x134)), Vec4(64, 280, 1, 1), 0);
#endif
    func_001E744C(func_003704E8(AT(s32, 0x134)), 1);
}
}
