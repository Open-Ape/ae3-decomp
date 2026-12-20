#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float v4sf __attribute__((vector_size(16)));

struct Self {
    u8 pad0[0x30];
    v4sf pos;
};

struct Actor {
    struct Vtable *vt;
    u8 pad4[0x30 - 4];
    v4sf pos;
};

/* Message layout inferred from the stores before the virtual call. */
struct Hit {
    s128 v, zero;
    f32 value;
    s128 kind;
    s64 serial;
};
struct Vtable {
    char pad[24];
    s32 (*fire)(Actor *, Self *, s32, Hit *);
};
extern "C" {
Actor *func_00221644(void);
extern s64 D_006A2F28;
extern s128 D_00716950;
}

/* Send an upward impulse when the target is within 30 units. */
extern "C" void func_005C64EC(Self *self)
{
    if (func_00221644() == 0)
        return;
    Actor *target = func_00221644();
    v4sf d = __builtin_mips5900_vsub(15, target->pos, self->pos, target->pos);
    v4sf m = __builtin_mips5900_vmul(15, d, d, d);
    m = __builtin_mips5900_vaddbc(11, m, m, 2, m);
    m = __builtin_mips5900_vaddbc(15, m, m, 4, m);
    f32 length2;
    /* matching device: read the low word of the dot product. */
    __asm__("sll %0,%1,0" : "=r"(length2) : "r"(m));
    if (__builtin_sqrtf(length2) < 30.0f) {
        /* matching device: pack the four lanes with ppacw. */
        s128 value = m2c_ee_vec4_bits(0.0f, 100.0f, 0.0f, 0.0f);
        Actor *actor = func_00221644();
        Hit hit;
        s64 serial = D_006A2F28++;
        /* matching device: keep the serial live until the final store through msg. */
        Hit *msg = &hit;
        hit.zero = 0;
        hit.v = value;
        hit.value = 10.0f;
        hit.kind = D_00716950;
        msg->serial = serial;
        actor->vt->fire(actor, self, 0, msg);
    }
}
