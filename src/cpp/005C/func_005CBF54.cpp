#include "m2c_ee_packed.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* Both one-field classes are returned through a hidden pointer. */
struct Handle {
    u16 id;
    Handle(const Handle &o) : id(o.id) {}
};
struct Timer {
    f32 value;
    Timer(const Timer &o) : value(o.value) {}
};

struct Effect {
    u8 pad[0x40];
    s128 scale;
};

/* Field roles inferred from the timer calls and the two effects. */
struct Bomb {
    u8 pad0[0x30];
    s128 position;
    u8 pad40[0x158];
    s32 remaining;
    u8 pad19C[0x170];
    f32 timer;
    bool active;
    f32 start, field318, duration;
};

extern "C" {
extern const char D_00717188[]; /* "fx_com_particle" */
extern const char D_00717198[]; /* "fx_com_Bomb1" */
f32 func_0037A6E4(f32 *);
Timer func_0037A6DC(f32);
Name func_0035AB88(const char *);
Handle func_00165578(const Name &, s128);
Effect *func_001652A8(const Handle &);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Spawns both effects and restarts the timer once it has passed one second. */
extern "C" s32 func_005CBF54(Bomb *self)
{
    if (func_0037A6E4(&self->timer) > 1.0f) {
        func_001652A8(func_00165578(func_0035AB88(D_00717188), self->position))->scale = pack(5.0f, 5.0f, 5.0f, 1.0f);
        func_001652A8(func_00165578(func_0035AB88(D_00717198), self->position))->scale = pack(5.0f, 5.0f, 5.0f, 1.0f);
        self->start = 0.0f;
        self->duration = 2.0f;
        self->remaining--;
        self->timer = func_0037A6DC(self->start).value;
        self->active = true;
        return 1;
    }
    return 0;
}
