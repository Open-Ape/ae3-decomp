#include "common.h"

namespace {
/* Layout inferred from the state queries and virtual call offsets. */
struct Event;
struct State;
struct StateOps {
    u8 pad[8];
    s32 (*kind)(State *);
    u8 padC[0xC];
    s32 (*step)(State *, Event *, s32);
};
struct State { StateOps *ops; };
struct Event {
    s32 value;
    State *state;
};
struct Part;
struct Handler;
struct Methods {
    u8 pad[0x2C];
    s32 (*tick)(Handler *, Part *);
    u8 pad30[0xC];
    s32 (*run)(Handler *, Part *);
    s32 (*update)(Handler *, Part *);
};
struct Handler { Methods *ops; };
struct Part {
    Handler *handler;
    State *state;
    void update() { handler->ops->update(handler, this); }
};
struct Model { u8 pad[0x40]; s128 position; };

typedef int Words __attribute__((vector_size(16)));

/* matching device: form the two pairs in integer registers before the final vector pack. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}
}

struct Matrix {
    u128 row[4];
    Matrix();
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_002764AC(Model *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

static inline Matrix RotY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = Pack(c, 0.0f, -s, 0.0f);
    u128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = pos;
    return Matrix(m);
}

namespace {
/* The component stride is 0xD0. Its output feeds the first palette animation. */
struct Animation {
    u8 pad[0x50];
    f32 input;
    u8 pad54[4];
};
struct Component {
    u8 pad[0xAC];
    f32 value;
    u8 padB0[0x20];
};
struct Actor {
    u8 pad[0x20];
    Model *model;
    u8 pad24[0x33C];
    u8 motion[0x104];
    Part part464;
    u8 pad46C[0x88];
    Part part4F4;
    u8 pad4FC[0x44];
    Part part540;
    u8 pad548[0x38];
    Part part580;
    u8 pad588[0x28];
    Part part5B0;
    u8 pad5B8[0x24];
    Part part5DC;
    u8 pad5E4[0x44];
    Part part628;
    u8 pad630[0x18];
    Part part648;
    u8 pad650[0xC];
    Part part65C;
    u8 pad664[0x90];
    f32 angle;
    u8 pad6F8[4];
    s32 index;
    bool rotate;
    u8 pad701[0x4F];
    Component component;
    Animation first;
    Animation second;
    Part part8D0;
};
}

extern "C" {
extern f32 D_00635488;
s128 func_00186FBC(void *, s128 *, s32);
void func_00276234(void *, s128 *);
void func_0019DBC4(Model *);
void func_002782E0(Model *);
void func_0017D92C(Component *);
void func_0017D074(Animation *);

s32 func_001A0FC8(Actor *self, Event *event)
{
    event->state->ops->step(event->state, event, event->value);
    self->part540.update();
    Part *p4F4 = &self->part4F4;
    p4F4->update();
    if (p4F4->state->ops->kind(self->part4F4.state) == 2)
        self->part464.update();
    Part *p580 = &self->part580;
    p580->update();
    self->part5B0.update();
    self->part5DC.update();
    s128 pos = self->model->position;
    s128 result = func_00186FBC(self->motion, &pos, 1);
    func_00276234(self->model, &result);
    Part *p628 = &self->part628;
    p628->update();
    Part *p648 = &self->part648;
    p648->update();
    Part &part = self->part65C;
    part.handler->ops->tick(part.handler, &part);

    if (p628->state->ops->kind(self->part628.state) == 2 &&
        p648->state->ops->kind(self->part648.state) == 2) {
        if (self->angle != 0.0f) {
            if (self->angle < 0.0f) {
                self->angle += D_00635488 * 4.0f;
                if (self->angle > 0.0f)
                    self->angle = 0.0f;
            } else {
                f32 zero = 0.0f;
                self->angle = zero >? (self->angle - D_00635488 * 4.0f);
            }
        }
    }
    if (p580->state->ops->kind(self->part580.state) == 2)
        func_0019DBC4(self->model);
    func_002782E0(self->model);
    Matrix *matrices = func_002764AC(self->model);
    if (self->rotate) {
        /* matching device: form the matrix offset before adding the matrix base. */
        Matrix *dst = (Matrix *)(((u32)self->index << 6) + (u32)matrices);
        *dst = *dst * RotY(self->angle);
    }

    func_0017D92C(&self->component);
    self->first.input = self->component.value;
    func_0017D074(&self->first);
    func_0017D074(&self->second);
    Part &extra = self->part8D0;
    extra.handler->ops->run(extra.handler, &extra);
    return 0;
}
}
