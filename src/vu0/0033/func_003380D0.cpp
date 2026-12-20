/* matching device: use VU0 for the two vertical offsets. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

namespace {
/* The mask test suggests visibility. The point and radius are copied together. */
struct Model { u8 pad[0x20]; u64 mask; };
struct View { u8 pad[0x58]; u64 mask; };
struct State {
    Model *model;
    u8 pad4[0x24];
    f32 width, height;
    u8 pad30[0x10];
};

struct Matrix { s128 x, y, z, w; };
struct Sphere { s128 point; f32 radius; };
struct Object {
    u8 pad[0x30];
    s128 center;
    u8 pad40[0x50];
    State state;
    s128 offset;
    s128 position;
    u8 padF0[0x2C];
    f32 y;
    u8 pad120[0x220];
    Matrix transform;
    u8 pad380[0x40];
    Sphere sphere;
    u8 pad3E0[0x19];
    u8 active;
    u8 pad3FA[0x16];
    Vec raised;
    s128 direction;
};
}

extern "C" {
void func_00355BF0(void *, s128);
void func_0033A950(State *, u8);
void func_0033A404(State *, Matrix *);
void *func_00281870();
View *func_00281994(void *);
void func_0033A9D8(State *);
void func_00285774(s32, s128, s32, s32, f32);
}

static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: select the low word from each input. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    s128 hi = m2c_ee_pcpyud(p, p);
    return m2c_ee_pcpyld(hi, lo);
}

static inline s128 Raise(Vec v, f32 y)
{
    /* matching device: pack a vertical offset from scalar float lanes. */
    Vec offset = (Vec)m2c_ee_vec4_bits(0, y, 0, 0);
    Vec result = __builtin_mips5900_vadd(15, v, offset, v);
    return (s128)result;
}

extern "C" void func_003380D0(Object *self)
{
    func_00355BF0(&self->offset, 0);
    State *state = &self->state;
    func_0033A950(state, self->active);
    func_0033A404(state, &self->transform);
    View *view = func_00281994(func_00281870());
    u64 inView = (view->mask & state->model->mask) != 0;
    state->width = (self->active & inView) ? 4.0f : 0.0f;
    state->height = 100.0f;
    func_0033A9D8(state);

    s128 p = SetY(self->position, self->y);
    self->center = p;
    self->raised = (Vec)Raise((Vec)p, 0.5f);
    self->direction = self->transform.z;
    func_00285774(4, Raise((Vec)p, 2.0f), (s32)self, 0, 4.0f);

    Sphere sphere;
    sphere.point = SetY(self->position, self->y);
    sphere.radius = 6.0f;
    self->sphere = sphere;
}
