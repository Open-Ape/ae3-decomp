// BreakableEntity_getMotionLength: value of the target's handle for this object, or 1.0f when there is no target, no key or no handle.
#include "common.h"
#include "game/entity/BreakableEntity.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline bool isZero(u128 v)
{
    v4si equal = __builtin_mips5900_pceqw((v4si)v, (v4si)(u128)0);
    v8hi mask = __builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)equal);
    /* matching device: keep the mask in t7 so the zero test uses all four lanes, as in playSoundIfNamed. */
    register u64 difference asm("t7");
    /* matching device: invert the four packed comparison results together. */
    __asm__("nor %0,$0,%1" : "=r"(difference) : "r"(mask));
    register u64 wide asm("t7") = difference == 0;
    register s32 r asm("t7");
    return r;
}

struct Name {
    u128 a, b;
    bool empty() const { return isZero(a) && isZero(b); }
};

/* Layouts inferred from the field reads. */
struct Target {
    u8 pad0[0xFC];
    s32 handle;
};

extern "C" f32 Animator_getLength(s32, s32);

extern "C" f32 BreakableEntity_getMotionLength(BreakableEntity *self)
{
    Target *target = (Target *)self->model;
    if (target == 0)
        return 1.0f;
    Name key = *(Name *)&self->animation;
    if (key.empty())
        return 1.0f;
    if (target->handle != 0)
        return Animator_getLength(target->handle, 0);
    return 1.0f;
}
