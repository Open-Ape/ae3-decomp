#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Lerp_001E23BC {
    v4sf cur;
    v4sf target;
    bool active;
    u8 pad21[3];
    f32 time;
    u8 pad28[0x30 - 0x28];
    v4sf from;
    f32 duration;
};

extern "C" f32 D_00635488;

#ifdef VERSION_SCPS_15096
extern "C" void func_JP_001E0A18(Lerp_001E23BC **);

extern "C" void func_001E23BC(Lerp_001E23BC **pp)
{
    Lerp_001E23BC *o = *pp;
    if (!o->active) {
        return;
    }
    f32 t = o->time + D_00635488;
    o->time = t;
    if (o->duration != 0.0f) {
        f32 r = t / o->duration;
        v4sf a = __builtin_mips5900_vmulf(15, o->from, 1.0f - r, a);
        v4sf b = __builtin_mips5900_vmulf(15, o->target, r, b);
        o->cur = __builtin_mips5900_vadd(15, a, b, a);
        if (!(o->duration <= t))
            return;
    }
    func_JP_001E0A18(pp);
    /* matching device: keep the finish call before the epilogue. */
    __asm__ volatile("" ::: "memory");
}
#else
extern "C" void func_001E23BC(Lerp_001E23BC **pp)
{
    Lerp_001E23BC *o = *pp;
    if (!o->active) {
        return;
    }
    f32 t = o->time + D_00635488;
    o->time = t;
    if (o->duration == 0.0f) {
        o->cur = o->target;
        o->active = false;
        return;
    }
    f32 r = t / o->duration;
    v4sf target = o->target;
    v4sf a = __builtin_mips5900_vmulf(15, o->from, 1.0f - r, a);
    v4sf b = __builtin_mips5900_vmulf(15, o->target, r, b);
    o->cur = __builtin_mips5900_vadd(15, a, b, a);
    if (o->duration <= t) {
        o->cur = target;
        o->active = false;
    }
}
#endif
