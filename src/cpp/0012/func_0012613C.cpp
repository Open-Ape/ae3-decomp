#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si position(f32 x, f32 y)
{
    f32 one = 1.0f;
    v4si xy, zw;
    /* matching device: pack the high pair of unit lanes. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(one), "r"(one));
    /* matching device: pack the two position lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Vec4;

struct ElemRef {
    Vec4 *p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Layout inferred from the image setup, position and color stores. */
struct Sprite {
    s32 id;
    u32 flags;
    f32 x, y, cx, cy;
    u8 pad18[0x44 - 0x18];
    f32 ox, oy, rx, ry, rz;
    f32 pivotX, pivotY;
    u16 width, height;
    f32 u0, v0, u1, v1;
    u32 colors[4];
    u8 layer, mode;

    void tint(u32 c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};

extern "C" {
Sprite *func_002886C0(s32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, u8);
s32 func_002885D8(s32, const char *);
s32 func_00288684(s32, const char *);
void func_002889A8(Sprite *, f32, f32, f32, f32);

extern s32 D_00631A70;
s32 func_0037052C(s32);
void *func_003704E8(s32);
f32 func_001E74AC(void *, f32);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, v4si);
#else
void func_001E7614(void *, v4si, u8);
#endif
Vec4 func_001E3F80(void *);
}

/* Inferred from the opacity ramp and horizontal scroll. */
struct Overlay {
    u8 pad[0x20];
    f32 x, pad24, y, pad2C;
    f32 amount, step;
    u8 active, visible;
};

extern "C" void func_0012613C(Overlay *self)
{
    /* matching device: separate decay stores preserve the two ramp paths. */
    if (self->active) {
        if ((s32)(self->amount * 100.0f) == 100)
            self->amount = 1.0f;
        else if (self->amount > 1.0f)
            self->amount -= self->step;
        else if (self->amount < 1.0f)
            self->amount += self->step;
        self->step *= 0.86f;
    } else {
        if ((s32)(self->amount * 100.0f) == 0)
            self->amount = 0.0f;
        else if (self->amount > 0.0f)
            self->amount -= self->step;
        else if (self->amount < 0.0f)
            self->amount += self->step;
        self->step *= 0.86f;
    }

    f32 zero = 0.0f;
    if (self->amount >= zero) {
        f32 one = 1.0f;
        func_002885D8(3, ".draw");
        s32 tex = func_00288684(3, ".draw");
        Sprite *s = func_002886C0(3);
        func_00288AB0(s, tex, -1, -1);
        func_00288BD4(s, 0, 1);
        s->mode = 6;
        s->layer = 0;
        s->ox = 0.5f;
        s->oy = 0.5f;
        s->pivotX = 0.5f;
        s->pivotY = 0.5f;
        s->tint(0x60000000);
        func_002889A8(s, zero, zero, one, self->amount * 0.125f);
        s->u0 = zero;
        s->v0 = zero;
        s->u1 = one;
        s->v1 = one;
        s->flags |= 2;
    }

    if ((u8)func_0037052C(D_00631A70)) {
        if (self->visible)
            func_001E74AC(func_003704E8(D_00631A70), 1.0f);
        else
            func_001E74AC(func_003704E8(D_00631A70), zero);
        self->x -= 3.0f;
#ifdef VERSION_SCPS_15096
        func_001E7614(func_003704E8(D_00631A70), position(self->x, self->y));
#else
        func_001E7614(func_003704E8(D_00631A70), position(self->x, self->y), 0);
#endif
        if (func_001E3F80(func_003704E8(D_00631A70))[0] <= -10.0f)
            self->x = 512.0f;
    }
}
