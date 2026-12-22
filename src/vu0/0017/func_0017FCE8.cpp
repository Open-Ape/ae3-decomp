/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef m2c_ee_v4si Words;
typedef m2c_ee_v2di Pair;
/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* Inferred from the step initializer, func_0017FCBC. */
struct Body {
    u8 pad[0x40];
    s128 position;
    u8 pad50[0x20];
    s128 facing;
};

struct TurnStep {
    void *vt;
    Body *body;
    s32 mode;
    f32 speed;
    f32 deceleration;
    u8 pad14[0xC];
    s128 direction;
    s128 target;
    f32 delay;
    f32 turnRate;
    f32 riseSpeed;
    f32 riseRate;
};

struct Point { s128 q; };

extern "C" {
s128 func_00187F68(const s128 *, const s128 *, f32);
s32 func_0018B5E8(void *, s32);
void func_00276234(Body *, const s128 *);
void func_0027655C(Body *, s128);
extern f32 D_00635488;
}

/* Finishes clearing W: `high` holds Z and the new W in its low pair after the rotation. */
static inline s128 JoinHigh(s128 high, s128 v)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(high), v);
}

/* matching device: reduce an equality mask to a flag. The second operand only fixes the order of the steps. */
template<class T> static inline s32 AllEqual(Words mask, T after)
{
    s32 equal;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(equal) : "r"(mask), "r"(after));
    return equal;
}

static inline s128 Up()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return (s128)__builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec Scaled(Vec v, f32 k)
{
    return __builtin_mips5900_vmulf(15, v, k, v);
}

/* Turns the body towards the target direction while it moves on and rises. */
extern "C" s32 func_0017FCE8(TurnStep *self, void *steps)
{
    s128 facing;
    Point position;
    bool done = false;
    Body *body = self->body;
    position.q = body->position;
    facing = body->facing;

    /* matching device: keep the remaining speed in $f1. */
    register f32 speed asm("$f1") = self->speed;
    speed -= self->deceleration * D_00635488;
    self->speed = speed;
    if (speed < 0.0f) {
        self->speed = 0.0f;
        self->delay -= D_00635488;
        if (self->delay < 0.0f)
            done = true;
    }

    facing = func_00187F68(&facing, &self->target, self->turnRate * D_00635488);

    /* Compare the new direction with up and with the target, ignoring W. */
    s128 facingHigh = m2c_ee_ppacw_bits(0.0f, facing);
    /* matching device: fix the registers of the target and its upper pair, and pack it after the direction. */
    register s128 target asm("t2") = self->target;
    register s128 targetHigh asm("t4");
    asm("ppacw %0,%1,%2" : "=r"(targetHigh) : "r"(0.0f), "r"(target), "r"(facingHigh));
    Words targetXyz = (Words)JoinHigh(targetHigh, target);
    Words facingXyz = (Words)JoinHigh(facingHigh, facing);
    s128 up = Up();
    Words upXyz = (Words)JoinHigh(m2c_ee_ppacw_bits(0.0f, up), up);
    Words targetMask = __builtin_mips5900_pceqw(facingXyz, targetXyz);
    Words upMask = __builtin_mips5900_pceqw(facingXyz, upXyz);
    s32 facesUp = AllEqual(upMask, targetMask);
    s32 facesTarget = AllEqual(targetMask, facesUp);
    /* matching device: convert the first flag after the second one is ready. */
    asm("" : "+r"(facesUp) : "r"(facesTarget));
    bool upright = facesUp;
    if (facesTarget)
        self->target = Up();
    if (done) {
        if (upright)
            func_0018B5E8(steps, 2);
    }

    Vec step = Scaled(Scaled((Vec)self->direction, self->speed), D_00635488);
    Vec next = __builtin_mips5900_vadd(15, (Vec)position.q, step, step);
    self->riseSpeed += self->riseRate * D_00635488;
    Vec rise = Scaled(Scaled((Vec)Up(), self->riseSpeed), D_00635488);
    *(Vec *)&position.q = __builtin_mips5900_vadd(15, next, rise, next);
    func_00276234(self->body, &position.q);
    func_0027655C(self->body, facing);
    return 0;
}
