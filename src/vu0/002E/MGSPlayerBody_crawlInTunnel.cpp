/* Lets a direction follow an input vector and turns and moves the owner along it: the direction snaps to the input or
   to Z once they are close enough, and the input across it adds a turn. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and the VU0 constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* The class of src/vu0_nzd/002D/movement_states.cpp, with its member names. */
struct State {
    u8 pad0[0x220];
    Vec facing;      /* 0x220 */
    Vec motion;      /* 0x230 */
    u8 pad240[0x10];
    Vec turn;        /* 0x250 */
    u8 pad260[0x110];
    Vec direction;   /* 0x370 */
    u8 pad380[0x310];
    Vec input;       /* 0x690 */
    u8 pad6A0[0x34];
    f32 speed;       /* 0x6D4 */
    u8 pad6D8[0x1C];
    u32 flags;       /* 0x6F4 */
    u8 pad6F8[0x58];
#ifndef VERSION_SCPS_15096
    f32 scale;       /* 0x750, not in the Japanese version */
#endif
};

extern "C" void MGSPlayerBody_crawlInTunnel(State *self);

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }

static inline f32 magnitude(f32 x)
{
    f32 r;
    /* matching device: written out, the instruction is scheduled later than the builtin. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

/* A step and a turn of the owner. The Japanese version does not scale them.
   matching device: a macro for the turn, so that the product is formed in the variable it is assigned to. */
#ifdef VERSION_SCPS_15096
static inline Vec scaled(State *, Vec step) { return step; }
#define SCALED_TURN(self, turn) (turn)
#else
static inline Vec scaled(State *self, Vec step) { return scale(step, self->scale); }
#define SCALED_TURN(self, turn) ((turn) * (self)->scale)
#endif

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline Vec unit(Vec v)
{
    /* matching device: one variable holds the squared length and then the unit vector. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec unitZ()
{
    Vec v; /* its lanes are written by the two operations */
    v = __builtin_mips5900_vsub(11, vz, vz, v);
    return __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
}

static inline Vec pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack ZW before XY. */
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return (Vec)m2c_ee_ppacw(zw, xy);
}

void MGSPlayerBody_crawlInTunnel(State *self)
{
    if (self->speed < 0.5f) {
        self->direction = unitZ();
        return;
    }
    /* matching device: the input and the direction are kept as 128-bit integers. */
    s128 input = *(s128 *)&self->input;
    Vec direction = self->direction;
    Vec in = (Vec)input;
    f32 along = dot(in, direction);
    /* matching device: hold the product in a float register. */
    asm("" : "+f"(along));
    if (magnitude(dot(self->direction, unit(in))) > 0.8f) {
        /* matching device: compute the unit vector again. */
        asm("" : "+j"(in));
        self->direction = unit(in);
        if (along < 0.0f)
            self->direction = scale(self->direction, -1.0f);
    }
    if (dot(self->direction, unitZ()) > 0.8f)
        self->direction = unitZ();

    s128 now = *(s128 *)&self->direction;

    f32 side = dot((Vec)input, (Vec)now);
    f32 amount = side;
    if (!(self->flags & 0x1008) && self->speed >= 0.2f && magnitude(side) > 0.5f) {
        self->flags &= ~0x4000000;
        self->motion = add(self->motion, scaled(self, scale(scale(scale(self->facing, self->speed), side), -0.2f)));
        if (side > 0.0f)
            self->flags |= 0x4000000;
    }
    f32 cross = getX(input) * getZ(now) - getZ(input) * getX(now);
    amount = magnitude(amount);
    if (amount < 0.8f) {
        amount = SCALED_TURN(self, (1.0f - amount) * self->speed);
        if (cross < 0.0f)
            cross = amount;
        else
            cross = -amount;
        f32 zero = 0.0f;
        self->turn = add(self->turn, pack(zero, cross * 0.034906581f, zero, zero));
    }
}
