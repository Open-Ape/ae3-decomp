#include "common.h"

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

struct Formats {
    const char *f[2];
};

extern "C" {
s32 func_003704E8(s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, v4si);
#else
void func_001E7614(s32, v4si, u8);
#endif
s32 func_001E8D68(const char *, const char *);
int sprintf(char *, const char *, ...);
extern const Formats D_006FD010, D_006FD028;
extern const char D_006FD030[];
extern const char D_006FD040[];
extern s32 D_006354CC;

#ifdef VERSION_SCPS_15096
void func_002D3110(u8 *self)
{
    char buf[64];
    s32 t = *(s32 *)(self + 0xF0);
    s32 m = t / 60;
    sprintf(buf, "%02d:%02d:%02d", m / 60, m % 60, t % 60);
    *(s32 *)(self + 0x108) = func_001E8D68("dummy", buf);
    func_001E7614(func_003704E8(*(s32 *)(self + 0x108)), Vec4(300, 104, 1, 1));
    sprintf(buf, "%2dまい", *(s32 *)(self + 0xEC));
    *(s32 *)(self + 0x110) = func_001E8D68("dummy", buf);
    func_001E7614(func_003704E8(*(s32 *)(self + 0x110)), Vec4(356, 144, 1, 1));
    sprintf(buf, "%2dひき", *(s32 *)(self + 0xE8));
    *(s32 *)(self + 0x10C) = func_001E8D68("dummy", buf);
    func_001E7614(func_003704E8(*(s32 *)(self + 0x10C)), Vec4(356, 184, 1, 1));
}
#else
void func_002D3110(u8 *self)
{
    char buf[64];
    Formats a = D_006FD010;
    Formats b = D_006FD028;
    s32 t = *(s32 *)(self + 0xF0);
    s32 jp = D_006354CC == 14;
    s32 m = t / 60;
    sprintf(buf, D_006FD030, m / 60, m % 60, t % 60);
    *(s32 *)(self + 0x108) = func_001E8D68(D_006FD040, buf);
    func_001E7614(func_003704E8(*(s32 *)(self + 0x108)), Vec4(300, 104, 1, 1), 0);
    sprintf(buf, a.f[jp], *(s32 *)(self + 0xEC));
    *(s32 *)(self + 0x110) = func_001E8D68(D_006FD040, buf);
    func_001E7614(func_003704E8(*(s32 *)(self + 0x110)), Vec4(356, 144, 1, 1), 0);
    sprintf(buf, b.f[jp], *(s32 *)(self + 0xE8));
    *(s32 *)(self + 0x10C) = func_001E8D68(D_006FD040, buf);
    func_001E7614(func_003704E8(*(s32 *)(self + 0x10C)), Vec4(356, 184, 1, 1), 0);
}
#endif
}
