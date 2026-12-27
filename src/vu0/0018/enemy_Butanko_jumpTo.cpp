/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for this instruction order. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Object {
    u8 pad[0x40];
    /* A plain 128-bit field: a union with the vector view would order this load
       against the pointer store that follows it. */
    s128 position;
};
struct Horizontal {
    s32 base;
    Object *object;
    u8 pad[0x18];
    s128 target;
    u8 gap[0x2C];
    s32 mode;
    f32 elapsed, duration;
    bool flag, active;
    f32 progress;
    u8 pad70[0x14];
    s32 state[3];
};
struct Vertical {
    s32 base;
    Object *object;
    u8 pad[0x14];
    f32 duration;
    u8 pad20[0x14];
    s32 state[3];
};
struct Self {
    u8 pad[0x20];
    Object *object;
    u8 gap[0x450 - 0x20 - 4];
    Horizontal horizontal;
    Vertical vertical;
    u8 tail[0x780 - 0x450 - 0xD0];
    s128 target;
};

extern "C" {
int enemy_ActionMachine_dispatch(void *,int) throw();
void enemy_Jump_begin(Vertical *, int, f32, f32, f32, f32) throw();
void enemy_Move_begin(void *, f32, f32, f32) throw();
}

static inline f32 GetX(Vec v)
{
    f32 f;
    /* matching device: sign-extend the low word before the float transfer. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(s128 v)
{
    return GetX((Vec)m2c_ee_prot3w(v));
}

static inline f32 lengthXZ(Vec delta, f32 y)
{
    s128 q = (s128)delta;
    s128 xy;
    /* matching device: replace the Y lane before measuring horizontal distance. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(q));
    Vec v = (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(q,q),xy);
    Vec d = __builtin_mips5900_vmul(15,v,v,v);
    d = __builtin_mips5900_vaddbc(11,d,d,2,d);
    d = __builtin_mips5900_vaddbc(15,d,d,4,d);
    return __builtin_sqrtf(GetX(d));
}

/* matching device: keep a cleanup scope around the two motion updates. */
struct Scope { ~Scope() {} };
/* Starts a jump and times horizontal movement to reach the destination on landing. */
extern "C" void enemy_Butanko_jumpTo(Self *self, const s128 *destination, f32 height)
{
    Scope scope;
    f32 zero = 0;
    s128 target = *destination;
    enemy_ActionMachine_dispatch(self->vertical.state,1);
    Object *object = self->object;
    self->vertical.object = object;
    enemy_Jump_begin(&self->vertical, 0, GetY(object->position), GetY(target), height, 196.0f);
    Vec delta = __builtin_mips5900_vsub(15,(Vec)target,(Vec)self->object->position,(Vec)target);
    f32 duration = self->vertical.duration;
    f32 speed = lengthXZ(delta, zero) / duration;
    enemy_ActionMachine_dispatch(self->vertical.state,3);
    self->target = target;
    self->horizontal.object = self->object;
    self->horizontal.active = true;
    self->horizontal.mode = 2;
    enemy_Move_begin(&self->horizontal,speed,zero,zero);
    self->horizontal.target = target;
    self->horizontal.elapsed = zero;
    self->horizontal.progress = zero;
    self->horizontal.duration = duration;
    self->horizontal.flag = false;
    enemy_ActionMachine_dispatch(self->horizontal.state,3);
}
