#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

/* Layouts inferred from the uses below. */
/* matching device: a name held as two float vectors, whose loads stay behind the pointer loads. */
struct Name { Vec lo, hi; };
struct Model { u8 pad[0x40]; s128 position; };
struct Actor { u8 pad[0x14]; Model *model; };
struct Turn {
    void *vt;
    Actor *actor;
    u8 pad8[0x58];
    Vec position;
    Vec direction;
    s32 delay;
    f32 angle;
    f32 speed;
    bool silent;
};

extern "C" {
extern const Name D_007052E0;
s32 func_00276B68(Model *, const Name *, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
/* matching device: the position is a float vector here; the definition takes an integer quadword pointer. */
void func_00276234(Model *, const Vec *);
s32 func_00314B14(s32 *);
void func_00317EB4(s128);
/* matching device: the result is unused and declared void here; the definition returns u8. */
void func_00276598(Model *, f32);
void func_003103A8(Actor *, s32);
/* matching device: the vector is passed as floats here; the definition takes an integer quadword. */
void func_00276538(Model *, Vec);
f32 func_00276580(Model *);
}

static inline Vec axisY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline void play(Model *model, const Name &source)
{
    Name name = source;
    if (func_00276B68(model, &name, 0, 0, 0.0f))
        func_002767F4(model);
}

static inline void moveTo(Model *model, const Vec &position) { func_00276234(model, &position); }

extern "C" s32 func_0055E7F8(Turn *self)
{
    Actor *actor = self->actor;
    Model *model = actor->model;
    play(model, D_007052E0);
    func_002773D4(model, 0, 0);
    moveTo(model, sub(self->position, scale(axisY(), 6.5f)));
    if ((u8)func_00314B14(&self->delay)) {
        if (self->silent) {
            self->silent = false;
            self->speed = 0.8f;
            func_00317EB4(model->position);
        }
        if (self->speed < 0.168f)
            self->speed = self->speed + 0.002f;
        else if (self->speed > 0.17999999f)
            self->speed = self->speed - 0.01f;
        else
            self->speed = 0.17f;
        self->angle += self->speed;
        func_00276598(model, self->angle);
        if (self->speed > 0.17f)
            func_003103A8(actor, 2);
        else
            func_003103A8(actor, 0);
    } else {
        func_00276538(model, cross(axisY(), self->direction));
        self->angle = func_00276580(model);
    }
    return 0;
}
