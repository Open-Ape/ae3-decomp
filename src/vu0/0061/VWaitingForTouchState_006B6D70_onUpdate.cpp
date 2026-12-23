#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

typedef struct { u128 a, b; } Name;
typedef struct { u16 index, generation; } Handle;
/* Layout inferred from the owner, timer, and event initialization. */
typedef struct { u8 pad[0x14]; u8 *data; u8 pad18[0x28]; f32 timer; } VWaitingForTouchState_006B6D70;
typedef struct { void *table; u8 pad[0x3C]; f32 timer; int mode; u8 pad48[8]; } EntityState;
extern char D_0071C8A0[], VWaitingForEscape_006B6DC0_vtable[];
extern "C" {
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, const Name *);
void func_003781D0(VWaitingForTouchState_006B6D70 *, EntityState *);
void Timer_set(f32 *, f32);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
}

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

static inline void notify(VWaitingForTouchState_006B6D70 *self)
{
    EntityState *e = (EntityState *)operator new(sizeof(EntityState));
    const Name &key = Octaword_fromText(D_0071C8A0);
    EntityState_construct_base(e, &key);
    e->table = VWaitingForEscape_006B6DC0_vtable;
    Timer_set(&e->timer, 0.0f);
    e->mode = 0;
    func_003781D0(self, e);
}

extern char D_0071C888[];
extern "C" {
u128 func_0037A948();
Vec func_00359D08();
f32 func_0044C3A8(Vec);
u128 func_0047DACC(u128, f32);
void func_00165578(Handle *, const Name *, u128);
s32 func_001651E4(Handle *);
void *func_001652A8(u16 *);
s128 func_0044BD3C(f32, f32, f32, f32);

void VWaitingForTouchState_006B6D70_onUpdate(VWaitingForTouchState_006B6D70 *self)
{
    Timer_advance(&self->timer, 1.0f);
    if (Timer_get(&self->timer) > 0.2f) {
        u8 *p = self->data;
        if (!p[0x210])
            return;
        {
            const Name &key = Octaword_fromText(D_0071C888);
            Handle id;
            u128 pos = func_0037A948();

            Vec dir = func_00359D08();
            Vec v = __builtin_mips5900_vmulf(15, dir, 5.0f, dir);
            Vec sum = __builtin_mips5900_vadd(15, (Vec)pos, v, v);
            u128 at = func_0047DACC((u128)sum, func_0044C3A8(FIELD(p, Vec, 0xE0)));
            func_00165578(&id, &key, at);
            /* matching device: limit scheduling across this point. */
            while (0) {}
            if (func_001651E4(&id)) {
                u8 *object = (u8 *)func_001652A8(&id.index);
                FIELD(object, s128, 0x40) = func_0044BD3C(1.0f, 1.0f, 1.0f, 0.8f);
            }
        }
        notify(self);
    }
}
}
