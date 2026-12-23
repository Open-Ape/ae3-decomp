/* matching device: -mvu0-use-vf1-vf31 for the menu position sum. */
#include "m2c_ee_packed.h"
#include "quadword_pair.h"

typedef float Vec __attribute__((vector_size(16)));

/* Inferred from the menu updates and paired state and timer stores. */
struct Step { virtual ~Step(); };
struct Pair { s32 a, b; };
struct Item { u8 pad[0x10]; f32 x, y; };
struct Grid {
    u8 pad[128];
    s32 state[128], timer[128];

    void set(s32 i, s32 value)
    {
        timer[i] = 0;
        state[i] = value;
    }
};

struct Menu {
    u8 pad[0x238];
    u32 field238;
    Grid grid;
    u8 pad6BC[0x174];
    u8 list[0xC0];
    s32 handle;
    u8 pad8F4[0x18];
    s32 accepted;
    u8 pad910[0x138];
    f32 fade;
};

extern "C" {
#ifdef VERSION_SCPS_15096
extern s32 D_00649DC4;
extern char D_JP_006C4F40[];
#else
extern u8 D_00647930;
#endif
extern u8 D_00699D38[];
extern char D_006E7690[], D_006E8350[], D_006E8480[], D_006E8490[];
extern char D_006E8630[], D_006E8680[], D_006E8690[];
s32 func_0025B1E0(Step *);
Pair *func_00256F00(void *);
void func_0022EFB0(Menu *, f32);
void func_0022EFC4(Menu *, f32);
s32 func_0022EFE8(Menu *);
f32 func_0022EFF0(Menu *);
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
void func_0025B2AC(Step *);
void func_0028EBAC(f32, void *, s32, void *);
void Octaword_fromText(QuadwordPair *, const char *);
s32 func_001E8BE8(const char *, const char *, QuadwordPair);
Item *func_0028EB48(void *, s32, s32);
void func_001E7510(void *, m2c_ee_v4si);
void func_001E7708(void *, m2c_ee_v4si);
void func_001E744C(void *, s32);
s32 func_00257614(void *, s32, s32, s32);
void func_00362178(QuadwordPair *);
s32 func_0038AA78(void *, s32);
}

extern "C" void func_00232A68(Menu *self, Step *step)
{
    void *pad = D_00699D38;
    Pair pair;
    QuadwordPair alternate, name;
    switch (func_0025B1E0(step)) {
    case 0:
        self->grid.state[14] = 1;
        pair = *func_00256F00(self->list);
        for (s32 i = 0; i < 2; ++i) {
            if (i == pair.b)
                self->grid.set(i + 16, 1);
            else
                self->grid.set(i + 16, 0);
        }
        self->grid.state[13] = 1;
        func_0022EFB0(self, 0.3f);
        if ((u8)func_0037052C(self->handle))
            func_001F0268((void *)func_003704E8(self->handle));
        func_0025B2AC(step);
        /* Fall through. */
    case 1:
        func_0022EFF0(self);
        func_0028EBAC(self->fade, &self->field238, 14, 0);
        if (self->fade > 0.1f && !(u8)func_0037052C(self->handle)) {
#ifdef VERSION_SCPS_15096
            Octaword_fromText(&name, D_006E8350);
            self->handle = func_001E8BE8(D_JP_006C4F40, D_006E8680, name);
#else
            if (D_00647930) {
                Octaword_fromText(&name, D_006E8350);
                self->handle = func_001E8BE8(D_006E7690, D_006E8680, name);
            } else {
                Octaword_fromText(&alternate, D_006E8350);
                self->handle = func_001E8BE8(D_006E7690, D_006E8690, alternate);
            }
#endif
#ifdef VERSION_SCPS_15096
            Vec offset = (Vec)m2c_ee_vec4_bits(0.125f, 32.0f / D_00649DC4, 0, 0);
#else
            Vec offset = (Vec)m2c_ee_vec4_bits(0.03125f, 0.071428567f, 0, 0);
#endif
            Item *item = func_0028EB48(&self->field238, 15, 0);
            Vec pos = (Vec)m2c_ee_vec4_bits(item->x, item->y, 0, 0);
            pos = __builtin_mips5900_vadd(15, pos, offset, pos);
            func_001E7510((void *)func_003704E8(self->handle), (m2c_ee_v4si)pos);
#ifdef VERSION_SCPS_15096
            func_001E7708((void *)func_003704E8(self->handle), (m2c_ee_v4si)m2c_ee_vec4_bits(0.73f, 0.82f, 1, 1));
#else
            func_001E7708((void *)func_003704E8(self->handle), (m2c_ee_v4si)m2c_ee_vec4_bits(0.5f, 0.8f, 1, 1));
#endif
            func_001E744C((void *)func_003704E8(self->handle), 1);
        }
        if (!func_0022EFE8(self))
            func_0025B2AC(step);
        break;
    case 2:
        if (func_00257614(self->list, 0, 0, 0)) {
            Octaword_fromText(&name, D_006E8630);
            func_00362178(&name);
            pair = *func_00256F00(self->list);
            for (s32 i = 0; i < 2; ++i) {
                if (i == pair.b)
                    self->grid.set(i + 16, 1);
                else
                    self->grid.set(i + 16, 0);
            }
        } else if (func_0038AA78(pad, 0) == 5 || func_0038AA78(pad, 0) == 9 || func_0038AA78(pad, 0) == 6) {
            self->grid.state[13] = -1;
            Grid *grid = &self->grid;
            func_0022EFC4(self, 0.14f);
            if (func_0038AA78(pad, 0) == 5 || func_0038AA78(pad, 0) == 9) {
                Octaword_fromText(&name, D_006E8480);
                func_00362178(&name);
                pair = *func_00256F00(self->list);
                grid->set(pair.b + 16, 1);
                self->accepted = pair.b == 0;
                func_0025B2AC(step);
            } else if (func_0038AA78(pad, 0) == 6) {
                Octaword_fromText(&name, D_006E8490);
                func_00362178(&name);
                self->accepted = 0;
                func_0025B2AC(step);
            }
        }
        break;
    case 3:
        func_0022EFF0(self);
        func_0028EBAC(self->fade, &self->field238, 14, 0);
        if (self->fade < 0.1f && (u8)func_0037052C(self->handle))
            func_001F0268((void *)func_003704E8(self->handle));
        if (!func_0022EFE8(self))
            delete step;
        break;
    }
}
