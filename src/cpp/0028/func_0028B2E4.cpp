#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Vec {
    v4si v;
    Vec(f32 x, f32 y, f32 z, f32 w)
    {
        /* matching device: keep Z and W packed ahead of the XY constants */
#ifdef VERSION_SCPS_15096
        v4si xy;
        s128 zw;
#else
        v4si xy, zw;
#endif
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        v = __builtin_mips5900_ppacw((v4si)zw, xy);
    }
    ~Vec() {}
    operator v4si() const { return v; }
};

typedef struct {
    u8 pad0[0x238];
    s32 n238;
#ifdef VERSION_SCPS_15096
    u8 pad23C[0x56C - 0x23C];
#else
    u8 pad23C[4];
    f32 f240;
    u8 pad244[0xC];
    v4si q250;
    u8 pad260[0x450];
#endif
    s32 h6B0;
} Self;

extern "C" {
s32 func_0037052C(s32) throw();
s32 func_003704E8(s32) throw();
void func_001F0268(s32) throw();
const char *func_0028E500(Self *) throw();
s32 func_001E8D68(const char *, const char *) throw();
void func_001E5FCC(s32, s32, f32) throw();
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, v4si) throw();
#else
void func_001E7510(s32, v4si) throw();
#endif
void func_001E7708(s32, v4si) throw();
void func_001E744C(s32, s32) throw();
void func_001E7484(s32, s32) throw();
void func_001E7490(s32, s32) throw();
void func_001E74CC(s32, s32) throw();
extern char D_006EEEC0[];
extern u8 D_006354D0;
}

#ifdef VERSION_SCPS_15096
extern "C" void func_0028B2E4(Self *self)
{
    f32 y;
    if (func_0037052C(self->h6B0) & 0xFF)
        func_001F0268(func_003704E8(self->h6B0));
    self->h6B0 = func_001E8D68(D_006EEEC0, func_0028E500(self));
    y = (1.0f - (f32)self->n238) * 20.0f + 54.0f;
    func_001E7614(func_003704E8(self->h6B0), Vec(87.0f, y, 1.0f, 1.0f));
    func_001E7708(func_003704E8(self->h6B0), Vec(1.0f, 0.9f, 1.0f, 1.0f));
    func_001E744C(func_003704E8(self->h6B0), 1);
    func_001E7484(func_003704E8(self->h6B0), 1);
    func_001E7490(func_003704E8(self->h6B0), 0);
    func_001E74CC(func_003704E8(self->h6B0), 0x69);
}
#else
extern "C" void func_0028B2E4(Self *self)
{
    f32 x;
    if (func_0037052C(self->h6B0) & 0xFF)
        func_001F0268(func_003704E8(self->h6B0));
    x = 54.0f;
    self->h6B0 = func_001E8D68(D_006EEEC0, func_0028E500(self));
    if (D_006354D0)
        x = (1.0f - (f32)self->n238) * 14.0f + x + 6.0f;
    else
        x = (1.0f - (f32)self->n238) * 20.0f + x;
    func_001E5FCC(func_003704E8(self->h6B0), 32, 0.5f);
    func_001E7510(func_003704E8(self->h6B0),
                  Vec((self->f240 + 87.0f) * 0.001953125f, x * 0.002232142724096775f, 1.0f, 1.0f));
    func_001E7708(func_003704E8(self->h6B0), self->q250);
    func_001E744C(func_003704E8(self->h6B0), 1);
    func_001E7484(func_003704E8(self->h6B0), 1);
    func_001E7490(func_003704E8(self->h6B0), 0);
    func_001E74CC(func_003704E8(self->h6B0), 0x69);
}
#endif
