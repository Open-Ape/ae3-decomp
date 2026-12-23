#include "common.h"

/* Inferred from the menu updates and paired state and timer stores. */
struct Step {
    virtual ~Step();
};
struct Pair {
    s32 a, b;
};
struct Name {
    s128 a, b;
};
struct Grid {
    u8 pad0[128];
    s32 state[128], timer[128];

    void set(s32 i, s32 value)
    {
        timer[i] = 0;
        state[i] = value;
    }
};
struct Menu {
    u8 pad0[0x238];
    u32 field238;
    Grid grid;
    u8 pad6BC[0xA4];
    s32 handle;
    u8 hideValue;
    u8 pad765[0xB];
    u8 list[0x19C];
    s32 accepted;
    u8 pad910[0x138];
    f32 fade;
};

extern "C" {
extern u8 D_00699D38[];
extern void *D_006981A8;
extern char D_006E8480[], D_006E8490[], D_006E8630[];
s32 func_0025B1E0(Step *);
void func_0025B2AC(Step *);
Pair *func_00256F00(void *);
s32 func_00257614(void *, s32, s32, s32);
void func_0022EFB0(Menu *, f32);
void func_0022EFC4(Menu *, f32);
s32 func_0022EFE8(Menu *);
f32 func_0022EFF0(Menu *);
void func_0028EBAC(f32, void *, s32, void *);
void Octaword_fromText(Name *, const char *);
void func_00362178(Name *);
void func_0035E638(s32, s32);
void func_0035E678(s32, s32);
f32 func_003679A4(void *, f32);
s32 func_0038AA78(void *, s32);
}

extern "C" void func_00232664(Menu *self, Step *step)
{
    void *pad = D_00699D38;
    Pair pair;
    Name name;
    switch (func_0025B1E0(step)) {
    case 0:
        self->grid.state[9] = 1;
        pair = *func_00256F00(self->list);
        for (s32 i = 0; i < 3; ++i) {
            if (i == pair.b)
                self->grid.set(i + 10, 1);
            else
                self->grid.set(i + 10, 0);
        }
        self->grid.state[13] = 1;
        func_0022EFB0(self, 0.3f);
        func_0025B2AC(step);
        /* Fall through. */
    case 1: {
        func_0022EFF0(self);
        func_0028EBAC(self->fade, &self->field238, 9, 0);
        if (!self->hideValue)
            func_0028EBAC(self->fade * 0.5f, &self->field238, 10, 0);
        f32 full = 1.0f;
        func_0035E678(self->handle, (s32)(func_003679A4(D_006981A8, full) * (full - self->fade) * 100.0f));
        if (!func_0022EFE8(self)) {
            func_0035E638(self->handle, 1);
            func_0025B2AC(step);
        }
        break;
    }
    case 2:
        if (func_00257614(self->list, 0, 0, 0)) {
            Octaword_fromText(&name, D_006E8630);
            func_00362178(&name);
            pair = *func_00256F00(self->list);
            for (s32 i = 0; i < 3; ++i) {
                if (i == pair.b)
                    self->grid.set(i + 10, 1);
                else
                    self->grid.set(i + 10, 0);
            }
        } else if (func_0038AA78(pad, 0) == 5 || func_0038AA78(pad, 0) == 9 || func_0038AA78(pad, 0) == 6) {
            if (func_0038AA78(pad, 0) == 5 || func_0038AA78(pad, 0) == 9) {
                Octaword_fromText(&name, D_006E8480);
                func_00362178(&name);
                pair = *func_00256F00(self->list);
                self->grid.set(pair.b + 10, 1);
                self->accepted = 1;
            } else if (func_0038AA78(pad, 0) == 6) {
                Octaword_fromText(&name, D_006E8490);
                func_00362178(&name);
                self->accepted = 0;
            }
            self->grid.state[13] = -1;
            func_0022EFC4(self, 0.14f);
            func_0025B2AC(step);
        }
        break;
    case 3:
        func_0022EFF0(self);
        func_0028EBAC(self->fade, &self->field238, 9, 0);
        if (!self->hideValue)
            func_0028EBAC(self->fade * 0.5f, &self->field238, 10, 0);
        if (!func_0022EFE8(self))
            delete step;
        break;
    }
}
