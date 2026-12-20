/* matching device: -fno-gcse retains the repeated dimension loads around the allocations. */
#include "common.h"
#include "m2c_ee_packed.h"

/* The two allocation sizes and the paired float stores suggest a grid of pairs. */
struct Name { u128 lo, hi; };
struct Pair { f32 x, y; };
struct Grid {
    const char *vt;
    u8 pad[0x5C];
    Name name;
    s32 width, height;
    f32 size;
    Pair *first, *second;
    s32 state;
    s128 pos;
};

extern "C" {
extern const char D_006B42B0[], D_00715A20[], D_00715A28[], D_00715A30[], D_00715A38[],
    D_00715A40[], D_00715A50[], D_00715A60[], D_00715A70[], D_00715A78[], D_00715A88[];
void func_0020AE70(Grid *, const char *, s32, const Name *, s32);
void func_0037C384(Grid *);
s32 func_0037BA5C(const char *, s32);
f32 func_0037B960(const char *, f32);
Pair *func_0036EDAC(s32, const char *, const char *);

static inline void clear(Pair *data, s32 n)
{
    /* Both loops repeatedly clear the first pair. The pointer never advances. */
    for (s32 i = 0; i < n; ++i) {
        data->x = 0.0f;
        data->y = 0.0f;
    }
}

void func_005BB918(Grid *self, const Name *name)
{
    func_0020AE70(self, D_00715A20, 0xB0, name, 5);
    self->vt = D_006B42B0;
    self->name = *name;
    self->state = 0;
    func_0037C384(self);
    self->width = func_0037BA5C(D_00715A28, 10);
    self->height = func_0037BA5C(D_00715A30, 10);
    self->size = func_0037B960(D_00715A38, 5.0f);
    f32 x = func_0037B960(D_00715A40, 0.0f);
    f32 y = func_0037B960(D_00715A50, 0.0f);
    /* matching device: carry Z in t4 across the integer size calculation. */
    register f32 z asm("t4") = func_0037B960(D_00715A60, 0.0f);
    __asm__("" : "+r"(z));
    /* matching device: pack XY in t6 so t5 is available for the row count. */
    register s128 xy asm("t6");
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    self->pos = m2c_ee_ppacw(m2c_ee_ppacw_bits(1.0f, z), xy);
    self->first = func_0036EDAC(self->width * self->height * sizeof(Pair), D_00715A70, D_00715A78);
    self->second = func_0036EDAC(self->width * self->height * sizeof(Pair), D_00715A88, D_00715A78);
    clear(self->first, self->width * self->height);
    clear(self->second, self->width * self->height);
}
}
