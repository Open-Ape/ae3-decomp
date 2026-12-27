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
Vec getPlayerPosition();
f32 Vector_dot(s128, s128);
f32 rangeSwitch_angleOfXZ(f32, f32);
void ValueInterfaceMap_update(Group *);
void EntityModel_update(void *);
Track *ValueInterfaceMap_get(Group *, const char *);
void ValueInterface_dropTarget(Track *);
void ValueInterface_reqVelocity(Track *, s128);
void ValueInterface_reqDst(Track *, s128, f32);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

/* matching device: the fixed two-cycle wait before the square root. */
static inline f32 length(Vec v)
{
    f32 root;
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(root) : "f"(Vector_dot((s128)v, (s128)v)) : "memory");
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
    Vec camera = getPlayerPosition();
    f32 distance = length(sub((Vec)position, camera));
    switch (self->state) {
    case IDLE:
        ValueInterface_dropTarget(ValueInterfaceMap_get(&self->group, D_0071B4F8));
        ValueInterface_reqVelocity(ValueInterfaceMap_get(&self->group, D_0071B4F8), m2c_ee_vec4_bits(0.0f, self->spin, 0.0f, 0.0f));
        if (distance < 160.0f)
            self->state = FACING;
        break;
    case FACING: {
        Pair offset = setY((Pair)sub(getPlayerPosition(), self->actor->position), 0.0f);
        f32 angle = 1.5707964f - rangeSwitch_angleOfXZ(getX(offset), getZ(offset));
        ValueInterface_reqDst(ValueInterfaceMap_get(&self->group, D_0071B4F8), m2c_ee_vec4_bits(0.0f, angle, 0.0f, 0.0f), 0.4f);
        if (distance < 20.0f) {
            ValueInterface_reqDst(ValueInterfaceMap_get(&self->group, D_0071B500), m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f), 0.2f);
            self->state = HIDDEN;
        } else if (distance > 160.0f) {
            self->state = IDLE;
        }
        break;
    }
    case HIDDEN:
        if (distance >= 20.0f) {
            ValueInterface_reqDst(ValueInterfaceMap_get(&self->group, D_0071B500), vec4(1.0f, 1.0f, 1.0f, 0.0f), 0.2f);
            self->state = FACING;
        }
        break;
    }
    ValueInterfaceMap_update(&self->group);
    EntityModel_update(self->object);
    /* matching device: keep the last call from becoming a jump. */
    asm("");
}
