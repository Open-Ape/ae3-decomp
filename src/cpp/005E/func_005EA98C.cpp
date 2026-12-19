#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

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
extern s64 D_006A2F28;
extern s128 D_007199F0;
}

/* matching device: pack the low words of two lanes. */
#define pair(a, b) ({ s128 r; __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })

/* When who is the current target, sends it message D_007199F0 with direction (0, 1, 0, 0) and a new serial. */
extern "C" void func_005EA98C(s32 a, s32 who, s32 b)
{
    if (who != func_00221644())
        return;
    s128 value = (s128)__builtin_mips5900_ppacw((v4si)pair(0.0f, 0.0f), (v4si)pair(1.0f, 0.0f));
    Actor *actor = (Actor *)func_00221644();
    Hit hit;
    Hit *msg = &hit;
    s64 serial = D_006A2F28++;
    hit.zero = 0;
    hit.v = value;
    hit.value = 0.0f;
    hit.kind = D_007199F0;
    msg->serial = serial;
    actor->vt->fire(actor, a, b, msg);
}
