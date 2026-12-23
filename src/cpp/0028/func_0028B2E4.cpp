#include "common.h"
#include "screen_layout.h"
#include "name_entry_panel.h"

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
/* matching device: the place is an object with a destructor, like the size of the letters. */
#define PLACE_VECTOR(x, y) Vec(x, y, 1.0f, 1.0f).v

extern "C" {
s32 func_0037052C(s32) throw();
s32 func_003704E8(s32) throw();
void func_001F0268(s32) throw();
const char *func_0028E500(Panel *) throw();
s32 func_001E8D68(const char *, const char *) throw();
void func_001E5FCC(s32, s32, f32) throw();
void func_001E7708(s32, v4si) throw();
void func_001E744C(s32, s32) throw();
void func_001E7484(s32, s32) throw();
void func_001E7490(s32, s32) throw();
void func_001E74CC(s32, s32) throw();
extern char D_006EEEC0[];
extern u8 D_006354D0;
}

#ifdef VERSION_SCPS_15096
/* Makes the label that shows the name, one line for each side. */
extern "C" void func_0028B2E4(Panel *self)
{
    f32 y;
    if (func_0037052C(self->label) & 0xFF)
        func_001F0268(func_003704E8(self->label));
    self->label = func_001E8D68(D_006EEEC0, func_0028E500(self));
    y = (1.0f - (f32)self->side) * 20.0f + 54.0f;
    PLACE_TEXT_WITH(PLACE_VECTOR, func_003704E8(self->label), 87.0f, y);
    func_001E7708(func_003704E8(self->label), Vec(1.0f, 0.9f, 1.0f, 1.0f));
    func_001E744C(func_003704E8(self->label), 1);
    func_001E7484(func_003704E8(self->label), 1);
    func_001E7490(func_003704E8(self->label), 0);
    func_001E74CC(func_003704E8(self->label), 0x69);
}
#else
extern "C" void func_0028B2E4(Panel *self)
{
    f32 x;
    if (func_0037052C(self->label) & 0xFF)
        func_001F0268(func_003704E8(self->label));
    x = 54.0f;
    self->label = func_001E8D68(D_006EEEC0, func_0028E500(self));
    if (D_006354D0)
        x = (1.0f - (f32)self->side) * 14.0f + x + 6.0f;
    else
        x = (1.0f - (f32)self->side) * 20.0f + x;
    func_001E5FCC(func_003704E8(self->label), 32, 0.5f);
    PLACE_TEXT_WITH(PLACE_VECTOR, func_003704E8(self->label), self->offset + 87.0f, x);
    func_001E7708(func_003704E8(self->label), self->letterSize);
    func_001E744C(func_003704E8(self->label), 1);
    func_001E7484(func_003704E8(self->label), 1);
    func_001E7490(func_003704E8(self->label), 0);
    func_001E74CC(func_003704E8(self->label), 0x69);
}
#endif
