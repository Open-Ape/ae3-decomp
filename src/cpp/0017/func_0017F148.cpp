#include "common.h"
#include "m2c_ee_packed.h"

struct Color {
    s128 q;

    Color(f32 r, f32 g, f32 b, f32 a)
    {
        s128 low = m2c_ee_ppacw_bits(g, r);
        s128 high = m2c_ee_ppacw_bits(a, b);
        q = m2c_ee_ppacw(high, low);
    }
};

/* Inferred from the color sequence and the calls that apply it. */
struct Stage {
    Color color;
    s32 frames;
};

struct ColorStep {
    void *vt;
    void *body;
    s32 mode;
    s32 stage;
    s32 frames;
    f32 blend;
};

extern "C" {
void func_00276274(void *, s128, f32);
void func_002762A0(void *);
s32 func_0018B5E8(void *, s32);
}

/* matching device: give the guard byte of the static table its address name. */
asm("D_00732230 = _ZGVZ13func_0017F148E6stages");

extern "C" s32 func_0017F148(ColorStep *self, void *steps)
{
    /* matching device: the label gives the table its address name. */
    static Stage stages[7] asm("D_00732240") = {
        { Color(0.5f, 0.25f, 0.25f, 0.8f), 1 },
        { Color(0.75f, 0.75f, 0.75f, 0.8f), 1 },
        { Color(1.0f, 0.0f, 0.0f, 0.7f), 2 },
        { Color(0.5f, 0.1f, 0.1f, 0.8f), 1 },
        { Color(0.75f, 0.75f, 0.75f, 0.8f), 2 },
        { Color(0.5f, 0.35f, 0.35f, 0.7f), 3 },
        { Color(1.0f, 1.0f, 1.0f, 0.0f), 1 },
    };

    if (self->frames) {
        self->frames--;
        return 0;
    }
    const Stage &stage = stages[self->stage];
    self->frames = stage.frames - 1;
    func_00276274(self->body, stage.color.q, self->blend);
    if (++self->stage == 7) {
        func_002762A0(self->body);
        func_0018B5E8(steps, 2);
    }
    return 0;
}
