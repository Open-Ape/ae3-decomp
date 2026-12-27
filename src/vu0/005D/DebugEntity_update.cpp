#include "game/entity/DebugEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Octaword Name;
extern "C" s128 simd_Vector_with(s128, s32, f32);

struct Lane {
    s128 *const vector;
    const s32 index;
    Lane(s128 *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        /* matching device: variable-lane read; the three nops belong to the retail sequence. */
        s128 t;
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(*vector));
        f32 f;
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
    void operator=(f32 value) const { s128 *v = vector; *v = simd_Vector_with(*v, index, value); }
};

struct Child { u8 pad[0x140]; s32 active; };
struct Parent { u8 pad[0xFC]; Child *child; };
struct Loop { const void *vt; u32 pad[2]; };

extern "C" {
extern const char D_00717CD0[];
extern const u8 DebugEventReceiver_vtable[];
extern f32 game_pictureTime;
Name Octaword_fromText(const char *);
void *getMotionTable();
s32 Animator_getMotionId(Child *, s32);
f32 Animator_getTime(Child *, s32);
void MotionTable_visitEvents(void *, s32, Loop *, f32, f32);
s32 Animator_advance(Child *, u8, s32, f32);
f32 fastSin(f32);
void Animator_updateSimulations(Child *);
}
/* matching device: the wrapper fixes the order in which the arguments are evaluated. */
static inline void play(void *t, s32 id, Loop *l, f32 a, f32 b) { MotionTable_visitEvents(t, id, l, a, b); }
extern "C" {
void DebugEntity_update(DebugEntity *self)
{
    const Name &key = Octaword_fromText(D_00717CD0);
    s32 match = sameName(self->settings.type.lo, key.lo) && sameName(self->settings.type.hi, key.hi);
    if ((u8)match) {
        Child *child = ((Parent *)self->model)->child;
        Loop loop;
        loop.vt = DebugEventReceiver_vtable;
        f32 step = game_pictureTime;
        void *ctx = getMotionTable();
        s32 id = Animator_getMotionId(child, 0);
        play(ctx, id, &loop, Animator_getTime(child, 0), step);
        Animator_advance(child, 1, 0, game_pictureTime);
        Lane((s128 *)&self->transform.position, 2) = Lane((s128 *)&self->transform.position, 2) + fastSin(self->angle);
        self->angle += 0.01f;
    }
    if (self->plays)
        Animator_advance(((Parent *)self->model)->child, self->f187, 0, game_pictureTime);
    Child *child = ((Parent *)self->model)->child;
    if (child->active)
        Animator_updateSimulations(child);
}
}
