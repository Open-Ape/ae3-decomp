#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

typedef struct { u128 a, b; } Name;
typedef struct { u16 index, generation; } Handle;
/* Layout inferred from the owner, timer, and event initialization. */
typedef struct { u8 pad[0x14]; u8 *data; u8 pad18[0x28]; f32 timer; } Scales_VWaitingForTouchState;
typedef struct { void *table; u8 pad[0x3C]; f32 timer; int mode; u8 pad48[8]; } EntityState;
extern char D_0071C8A0[], Scales_VWaitingForEscape_vtable[];
extern "C" {
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, const Name *);
void EntityState_changeTo(Scales_VWaitingForTouchState *, EntityState *);
void Timer_set(f32 *, f32);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
}

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

static inline void notify(Scales_VWaitingForTouchState *self)
{
    EntityState *e = (EntityState *)operator new(sizeof(EntityState));
    const Name &key = Octaword_fromText(D_0071C8A0);
    EntityState_construct_base(e, &key);
    e->table = Scales_VWaitingForEscape_vtable;
    Timer_set(&e->timer, 0.0f);
    e->mode = 0;
    EntityState_changeTo(self, e);
}

extern char D_0071C888[];
extern "C" {
u128 getPlayerPosition();
Vec randomDirectionInSpace();
f32 simd_getY(Vec);
u128 Vector_withHeight(u128, f32);
void effects_playAt(Handle *, const Name *, u128);
s32 EffectHandle_isAlive(Handle *);
void *EffectHandle_placement(u16 *);
s128 simd_Vector_make(f32, f32, f32, f32);

/* When the player steps on the scales, makes some smoke close to him and changes to the pressed state, at the earliest
 * after 0.2 seconds. */
void Scales_VWaitingForTouchState_onUpdate(Scales_VWaitingForTouchState *self)
{
    Timer_advance(&self->timer, 1.0f);
    if (Timer_get(&self->timer) > 0.2f) {
        u8 *p = self->data;
        if (!p[0x210])
            return;
        {
            const Name &key = Octaword_fromText(D_0071C888);
            Handle id;
            u128 pos = getPlayerPosition();

            Vec dir = randomDirectionInSpace();
            Vec v = __builtin_mips5900_vmulf(15, dir, 5.0f, dir);
            Vec sum = __builtin_mips5900_vadd(15, (Vec)pos, v, v);
            u128 at = Vector_withHeight((u128)sum, simd_getY(FIELD(p, Vec, 0xE0)));
            effects_playAt(&id, &key, at);
            /* matching device: limit scheduling across this point. */
            while (0) {}
            if (EffectHandle_isAlive(&id)) {
                u8 *object = (u8 *)EffectHandle_placement(&id.index);
                FIELD(object, s128, 0x40) = simd_Vector_make(1.0f, 1.0f, 1.0f, 0.8f);
            }
        }
        notify(self);
    }
}
}
