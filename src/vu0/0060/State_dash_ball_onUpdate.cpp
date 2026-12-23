/* matching device: -mvu0-use-vf1-vf31 enables the VU0 position differences. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef m2c_ee_v2di Pair;

/* Layouts inferred from the calls and field accesses. Names are guesses. */
struct Actor {
    u8 pad0[0x30];
    Vec position;
};
struct Track;
struct Group { void *head; };
struct State_dash_ball {
    u8 pad0[0x14];
    Actor *actor;
    u8 pad18[0x40];
    void *object;
    Group group;
    s32 state;
    f32 spin;
};

enum { IDLE = 200, FACING = 201, HIDDEN = 202 };

extern "C" {
extern const char D_0071B4F8[]; /* y_rot */
extern const char D_0071B500[]; /* scale */
Vec func_0037A948();
f32 func_004748AC(s128, s128);
f32 func_00381FF0(f32, f32);
void func_0037B064(Group *);
void func_0037EB9C(void *);
Track *func_0037B2D4(Group *, const char *);
void func_0038A434(Track *);
void func_0038A548(Track *, s128);
void func_0038A5E8(Track *, s128, f32);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

/* matching device: the fixed two-cycle wait before the square root. */
static inline f32 length(Vec v)
{
    f32 root;
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(root) : "f"(func_004748AC((s128)v, (s128)v)) : "memory");
    return root;
}

/* matching device: read the low word as float bits. */
static inline f32 getX(Pair v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getZ(Pair v)
{
    Pair zero = (Pair)(u128)0;
    return getX(__builtin_mips5900_pcpyud(v, zero));
}

/* matching device: interleave the new Y word with the original X. */
static inline Pair setY(Pair v, f32 y)
{
    Pair low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return __builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud(v, v), low);
}

/* matching device: pack the X/Y pair before the Z/W pair. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

extern "C" void State_dash_ball_onUpdate(State_dash_ball *self)
{
    /* matching device: hold the position in a general register across the call. */
    s128 position = *(s128 *)&self->actor->position;
    Vec camera = func_0037A948();
    f32 distance = length(sub((Vec)position, camera));
    switch (self->state) {
    case IDLE:
        func_0038A434(func_0037B2D4(&self->group, D_0071B4F8));
        func_0038A548(func_0037B2D4(&self->group, D_0071B4F8), m2c_ee_vec4_bits(0.0f, self->spin, 0.0f, 0.0f));
        if (distance < 160.0f)
            self->state = FACING;
        break;
    case FACING: {
        Pair offset = setY((Pair)sub(func_0037A948(), self->actor->position), 0.0f);
        f32 angle = 1.5707964f - func_00381FF0(getX(offset), getZ(offset));
        func_0038A5E8(func_0037B2D4(&self->group, D_0071B4F8), m2c_ee_vec4_bits(0.0f, angle, 0.0f, 0.0f), 0.4f);
        if (distance < 20.0f) {
            func_0038A5E8(func_0037B2D4(&self->group, D_0071B500), m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f), 0.2f);
            self->state = HIDDEN;
        } else if (distance > 160.0f) {
            self->state = IDLE;
        }
        break;
    }
    case HIDDEN:
        if (distance >= 20.0f) {
            func_0038A5E8(func_0037B2D4(&self->group, D_0071B500), vec4(1.0f, 1.0f, 1.0f, 0.0f), 0.2f);
            self->state = FACING;
        }
        break;
    }
    func_0037B064(&self->group);
    func_0037EB9C(self->object);
    /* matching device: keep the last call from becoming a jump. */
    asm("");
}
