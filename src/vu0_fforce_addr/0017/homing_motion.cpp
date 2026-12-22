/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations; -fforce-addr keeps the address of the
   direction in a saved register across the calls. */
// func_0017E558: steers a body toward its target. It turns the direction (at once, or by at most turnRate per second),
// accelerates up to the speed limit and moves the body. When the time runs out or the target gets farther away again,
// the sequence is told to continue. Names and types are inferred.
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Body {
    u8 pad00[0x40];
    Vec position;
    Vec velocity;
};

struct Chaser {
    u8 pad00[4];
    Body *body;
    u8 pad08[0x18];
    Vec target;
    u8 pad30[8];
    f32 speed;
    f32 maxSpeed;
    f32 acceleration;
    u8 pad44[4];
    f32 turnRate;
    u8 pad4C[0x14];
    f32 nearDistance;
    f32 timeLeft;
    u8 pad68;
    bool homing;
    bool stopped;
    bool reversed;
    f32 closest;
};

struct Sequence;
extern "C" {
extern f32 D_00635488;
void func_0017E32C(Chaser *, Vec *, Vec *) throw();
Vec func_00187F68(const Vec &, const Vec &, f32) throw();
void func_00276234(Body *, const Vec *) throw();
void func_00276538(Body *, Vec) throw();
s32 func_0018B5E8(Sequence *, s32) throw();
}

static inline Vec sum(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}
static inline f32 lengthSquared(Vec v)
{
    f32 x;
    /* matching device: extract the low word of the packed sum. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(sum(__builtin_mips5900_vmul(15, v, v, v))));
    return x;
}
static inline Vec normalized(Vec v)
{
    Vec d = sum(__builtin_mips5900_vmul(15, v, v, v));
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}
static inline Vec negated(Vec v)
{
    Vec r;
    r = __builtin_mips5900_vsub(15, unit, unit, r);
    return __builtin_mips5900_vsub(15, r, v, r);
}

extern "C" s32 func_0017E558(Chaser *self, Sequence *sequence)
{
    if (self->stopped)
        return 0;
    Vec offset = __builtin_mips5900_vsub(15, self->target, self->body->position, offset);
    Vec direction = self->reversed ? negated(self->body->velocity) : self->body->velocity;
    func_0017E32C(self, &offset, &direction);
    if (self->homing) {
        if (self->turnRate == 0.0f) {
            if (lengthSquared(offset) > 100.0f) {
                direction = normalized(offset);
                func_00276538(self->body, self->reversed ? negated(direction) : direction);
                if (self->reversed)
                    direction = negated(direction);
            }
        } else {
            f32 angle = self->turnRate * D_00635488;
            Vec turned = func_00187F68(direction, normalized(offset), angle);
            func_00276538(self->body, self->reversed ? negated(turned) : turned);
        }
    }
    if (self->acceleration == 0.0f)
        self->speed = self->maxSpeed;
    if (self->speed < self->maxSpeed)
        self->speed += self->acceleration * D_00635488;
    if (self->speed < 0.0f)
        self->speed = 0.0f;
    if (self->speed > self->maxSpeed)
        self->speed = self->maxSpeed;
    Vec step = __builtin_mips5900_vmulf(15, direction, self->speed, step);
    step = __builtin_mips5900_vmulf(15, step, D_00635488, step);
    Vec position = __builtin_mips5900_vadd(15, self->body->position, step, position);
    func_00276234(self->body, &position);
    bool done = false;
    if (self->timeLeft != 0.0f) {
        self->timeLeft -= D_00635488;
        if (self->timeLeft <= 0.0f)
            done = true;
    }
    f32 distance = lengthSquared(offset);
    if (self->closest == 0.0f) {
        if (distance < self->nearDistance)
            self->closest = distance;
    } else if (distance < self->closest) {
        self->closest = distance;
    } else {
        func_0018B5E8(sequence, 2);
        return 0;
    }
    if (done)
        func_0018B5E8(sequence, 2);
    return 0;
}
