/* matching device: use VU0 for the distance and point calculations. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Inferred from the mask test and the matrix lookup by name. */
struct Model { u8 pad[0x20]; u64 mask; };
struct View { u8 pad[0x58]; u64 mask; };
struct State { Model *model; u8 pad4[0x24]; f32 width, height; };
struct Controller { u8 pad[0x414]; s32 request; };
struct ControlLink { s32 field; Controller *controller; };
struct StateLink { s32 field; State *state; };
struct Matrix { s128 x, y, z, w; };

struct Object {
    u8 pad[0x64];
    ControlLink *control;
    StateLink *link;
    u8 pad6C[4];
    s128 offset;
    s128 position;
    u8 pad90[0x2C];
    f32 y;
    u8 padC0[0x1B0];
    s128 delta;
    u8 pad280[0x2C];
    f32 dy;
    u8 pad2B0[0x30];
    Matrix transform;
    u8 pad320[0x20];
    Matrix joint;
    s128 center;
    f32 radius;
    u8 pad394[0x18];
    s32 mode, phase;
    u8 pad3B4[0x14];
    u8 active, triggered;
    u8 pad3CA[3];
    u8 enabled;
    u8 pad3CE[0x22];
    s128 point;
};

extern "C" {
extern const char D_0070C790[];
s128 func_0020BC18();
u128 func_0047DACC(u128, f32);
void func_00355BF0(void *, s128);
/* matching device: the definition takes a u8. The 64-bit argument avoids a second zero extension of the flag. */
void func_0033A950(State *, u64);
void func_0033A404(State *, Matrix *);
void *func_00281870();
/* matching device: the definition returns the view pointer as s32. Same registers. */
View *func_00281994(void *);
s32 func_0033A4D0(State *, const char *);
/* matching device: the definition takes three s32 arguments and returns s32. Same registers. */
Matrix *func_0033A868(Matrix *, State *, s32);
void func_0033A9D8(State *);
void func_0034683C(Controller *);
/* matching device: the definition takes the object as s32. Same registers. */
void func_00285774(s32, s128, f32, Object *, s32);
}

static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: select the low word from each input. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    s128 hi = m2c_ee_pcpyud(p, p);
    return m2c_ee_pcpyld(hi, lo);
}

/* Move a point up. */
static inline s128 Raise(Vec v, f32 y)
{
    return (s128)__builtin_mips5900_vadd(15, v, (Vec)m2c_ee_vec4_bits(0, y, 0, 0), v);
}

/* Add an offset given by its four lanes. */
static inline s128 Offset(Vec v, f32 x, f32 y, f32 z, f32 w)
{
    Vec lo, hi, sum;

    /* matching device: pack the lanes from scalar words, low pair first. The early clobbers and the tied operand give
     * the high pair a register of its own, which the result then takes over. */
    asm("ppacw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=&r"(hi) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=&r"(sum) : "0"(hi), "r"(lo));
    return (s128)__builtin_mips5900_vadd(15, v, sum, v);
}

static inline f32 Length(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 x;
    /* matching device: read the low word of the sum as float bits. The t7 clobber keeps t7 out of the reload
     * registers of the whole function, so the constant addresses use t6 and t5. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(sq) : "t7");
    return __builtin_sqrtf(x);
}

static inline void Request(Controller *c, s32 request)
{
    c->request = request;
    func_0034683C(c);
}

/* Update the indicator state for the camera distance, answer the pending request and register a sphere above the
 * object. The purpose is inferred from the calls. */
extern "C" void func_0032AC80(Object *self)
{
    Matrix joint;
    s128 *offset = &self->offset;
    u64 active = self->active;
    State *state = self->link->state;
    Vec eye = (Vec)func_0020BC18();
    f32 height = self->y;
    Vec pos = (Vec)func_0047DACC(self->position, height);
    Vec target = (Vec)Raise(pos, 14.0f);
    Vec distance = __builtin_mips5900_vsub(15, eye, target, eye);
    if (Length(distance) < 15.0f)
        active = 0;

    func_0033A950(state, active);
    func_00355BF0(offset, 0);
    func_0033A404(state, &self->transform);
    View *view = func_00281994(func_00281870());
    u64 inView = (view->mask & state->model->mask) != 0;
    state->width = (active & inView) ? 8.0f : 0.0f;
    state->height = 100.0f;
    func_0033A868(&joint, state, func_0033A4D0(state, D_0070C790));
    self->joint = joint;
    func_0033A9D8(state);
    height = self->y;
    self->point = func_0047DACC(self->position, height);

    Controller *c = self->control->controller;
    if (self->mode == 4) {
        if (self->enabled) {
            if (self->phase == 0) {
                Request(c, 6);
                self->phase = 1;
            }
            if (self->phase == 1 && !self->triggered) {
                Request(c, 7);
                self->phase = 2;
            }
            if (self->phase == 2 && self->triggered) {
                Request(c, 8);
                self->phase = 1;
            }
        }
    } else if (self->mode != 5 && self->enabled && self->phase) {
        Request(c, 5);
        self->phase = 0;
    }

    Vec a = (Vec)SetY(self->position, self->y);
    Vec b = (Vec)SetY(self->delta, self->dy);
    Vec p = __builtin_mips5900_vadd(15, a, b, a);
    func_00285774(4, Offset(p, 0.0f, 16.0f, 0.0f, 0.0f), 13.0f, self, 0);
    self->triggered = 0;
    self->center = self->joint.w;
    self->radius = 15.0f;
}
