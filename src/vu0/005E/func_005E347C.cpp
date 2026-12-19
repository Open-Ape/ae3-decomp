#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

struct Self {
    u8 pad0[0x30];
    v4sf pos;
};

struct Target {
    u8 pad0[0x30];
    v4sf pos;
};

/* Inferred from the writes before each virtual call. The dispatch receives a pair of vectors, a scale, a message type and a serial number. */
struct Hit {
    s128 v, zero;
    f32 value;
    s128 kind;
    s64 serial;
};
struct Actor { struct Vtable *vt; };
struct Vtable {
    char pad[24];
    s32 (*fire)(Actor *, s32, s32, Hit *);
};
extern "C" {
int func_00221644(void);
f32 func_004748AC(v4sf, v4sf);
extern s64 D_006A2F28;
extern s128 D_00719000;
}

/* matching device: pack the low words of two lanes. */
#define pair(a, b) ({ s128 r; __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })

/* Within 20 units of the target, sends it message D_00719000 with direction (0, 100, 0, 0), value 10 and a new serial. */
extern "C" void func_005E347C(Self *self)
{
    if (func_00221644() == 0)
        return;
    Target *target = (Target *)func_00221644();
    v4sf d = __builtin_mips5900_vsub(15, target->pos, self->pos, d);
    if (__builtin_sqrtf(func_004748AC(d, d)) < 20.0f) {
        s128 value = (s128)__builtin_mips5900_ppacw((v4si)pair(0.0f, 0.0f), (v4si)pair(100.0f, 0.0f));
        Actor *actor = (Actor *)func_00221644();
        Hit hit;
        Hit *msg = &hit;
        s64 serial = D_006A2F28++;
        hit.zero = 0;
        hit.v = value;
        hit.value = 10.0f;
        hit.kind = D_00719000;
        msg->serial = serial;
        actor->vt->fire(actor, (s32)self, 0, msg);
    }
}
