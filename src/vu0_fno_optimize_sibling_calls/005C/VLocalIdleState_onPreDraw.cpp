#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* Fields inferred from the distance check and the two dispatch paths. */
struct Actor {
    u8 pad0[0x30];
    Vec position;
    u8 pad40[0x540 - 0x40];
    s32 id;
    u8 pad544[0x5C4 - 0x544];
    u8 flag5C4;
    u8 pad5C5[0x694 - 0x5C5];
    u8 flag694;
    u8 pad695[0x9EC - 0x695];
    u8 state[0xA78 - 0x9EC];
    u8 flagA78;
    u8 padA79[3];
    f32 range;
};

struct VLocalIdleState {
    u8 pad0[0x14];
    Actor *actor;
    u8 pad18[0x40 - 0x18];
    u8 data[1];
};

extern "C" {
u8 func_00207F84(void);
s32 func_002460A0(void *, Actor *);
void *func_002689F8(s32);
void *func_00268A50(s32);
s32 func_00285C44(void *, Actor *, s32, s32);
void func_00285C7C(void *, s32);
u32 func_00378E4C(void *);
s32 isDebugDisplayOn(void);
Vec func_0037A948(void);
u8 func_00381A78(void *);
u8 func_00381A94(void *);
f32 func_004748AC(Vec, Vec);
}

/* matching device: return the range comparison as a bool before testing the flags. */
static inline bool InRange(Actor *actor)
{
    Vec pos = func_0037A948();
    Vec d = __builtin_mips5900_vsub(15, pos, actor->position, pos);
    return __builtin_sqrtf(func_004748AC(d, d)) < actor->range;
}

/* matching device: -fno-optimize-sibling-calls keeps the final dispatch in the common frame. */
extern "C" void VLocalIdleState_onPreDraw(VLocalIdleState *self)
{
    u8 force = func_00207F84();
    bool sent = false;
    if (!InRange(self->actor))
        return;

    Actor *actor = self->actor;
    u8 enabled = actor->flagA78 ? 1 : actor->flag694;
    if (!enabled && !force)
        return;
    if (!actor->flag5C4 || force) {
        if (func_00381A78(actor->state) || force) {
            Actor *target = self->actor;
            sent = true;
            func_00285C44(func_002689F8(target->id), target, -1, 0);
        }
        if (func_00381A94(self->actor->state) || force) {
            Actor *target = self->actor;
            func_002460A0(func_00268A50(target->id), target);
        }
    }
    func_00378E4C(self->data);
    if (isDebugDisplayOn() && (sent || force))
        func_00285C7C(func_002689F8(self->actor->id), -1);
}
