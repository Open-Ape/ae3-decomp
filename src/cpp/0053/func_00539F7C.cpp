#include "common.h"

struct ScreenPoint;

struct ScreenLane {
    ScreenPoint *p;
    s32 i;
    ScreenLane(ScreenPoint *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct ScreenPoint {
    u128 q;
    ScreenLane operator[](s32 i) { return ScreenLane(this, i); }
};

inline ScreenLane::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Name { u128 lo, hi; };

/* Seven slots arranged in a ring. Fields inferred from the wrapped index and the per-slot offsets. */
struct Carousel {
    s32 states[7];
    u8 pad1C[0x14];
    void *models[7];
    u8 pad4C[0x44];
    f32 from[7];
    f32 to[7];
    u8 moving, backward;
    s32 index;
    s32 delay;
};

extern "C" {
extern u8 D_00699D38[];
extern void *D_006925D4;
extern const Name D_006F43F0, D_006F4410;
void *func_002405B8();
u128 func_00268888(void *);
u128 func_002544B4(void *, u128);
void func_0038C44C(void *, f32, f32, f32);
/* matching device: read the pressed button as an integer; the definition returns a pointer type. */
s32 func_0038AA78(void *, s32);
s32 func_00362178(const Name &);
}

static inline bool pressed(s32 button)
{
    return func_0038AA78(D_00699D38, 4) == button;
}

/* Moves the cursor to the selected slot and turns the ring by one slot in the chosen direction. */
extern "C" void func_00539F7C(Carousel *self)
{
    void *camera = func_002405B8();
    ScreenPoint p;
    p.q = func_002544B4(camera, func_00268888(self->models[self->index]));
    f32 x, y;
    /* matching device: read both lanes in one expression, so the lane proxies get separate stack slots. */
    x = (p[0] + 1.0f) * 0.5f, y = (p[1] + 1.0f) * 0.5f;
    func_0038C44C(D_006925D4, x, y, 0.08f);

    bool forward;
    if (self->states[self->index] == 2) {
        if (pressed(1) && !self->moving)
            forward = true;
        else if (pressed(2) && !self->moving)
            forward = false;
        else if (pressed(4) && !self->moving)
            forward = true;
        else if (pressed(3) && !self->moving)
            forward = false;
        else
            return;
    } else {
        if (--self->delay != -1)
            return;
        forward = !self->backward;
    }
    self->moving = true;
    s32 slot = self->index;
    s32 i;
    for (i = 0; i < 7; i++) {
        self->from[slot] = i * 0.8971428f + 2.4422219f;
        slot = slot >= 6 ? slot - 6 : slot + 1;
    }
    Name sound;
    if (forward) {
        sound = D_006F43F0;
        func_00362178(sound);
        if (self->index >= 6)
            self->index = self->index - 6;
        else
            self->index = self->index + 1;
        self->backward = false;
    } else {
        sound = D_006F4410;
        func_00362178(sound);
        if (self->index <= 0)
            self->index = self->index + 6;
        else
            self->index = self->index - 1;
        self->backward = true;
    }
    slot = self->index;
    for (i = 0; i < 7; i++) {
        self->to[slot] = i * 0.8971428f + 2.4422219f;
        slot = slot >= 6 ? slot - 6 : slot + 1;
    }
}
