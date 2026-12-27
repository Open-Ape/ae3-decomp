/* matching device: enable VU0 position arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

typedef struct { u128 a, b; } Name;
typedef struct { u16 index, generation; } Handle;
/* Layout inferred from the owner, timer, and event initialization. */
typedef struct { u8 pad[0x14]; u8 *data; u8 pad18[0x28]; f32 timer; s32 state; } Scales_VWaitingForEscape;
typedef struct { void *table; u8 pad[0x3C]; f32 timer; int mode; u8 pad48[8]; } EntityState;
extern char D_0071C838[], Scales_VWaitingForTouchState_vtable[];
extern "C" {
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, const Name *);
void EntityState_changeTo(Scales_VWaitingForEscape *, EntityState *);
void Timer_set(f32 *, f32);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
}

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

static inline void notify(Scales_VWaitingForEscape *self, f32 start)
{
    EntityState *e = (EntityState *)operator new(sizeof(EntityState));
    const Name &key = Octaword_fromText(D_0071C838);
    EntityState_construct_base(e, &key);
    e->table = Scales_VWaitingForTouchState_vtable;
    Timer_set(&e->timer, start);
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

/* Holds the plate 2.8 units down with the trigger on while the player stands on it, and frees it with some smoke 0.1
 * seconds after he left. */
void Scales_VWaitingForEscape_onUpdate(Scales_VWaitingForEscape *self)
{
    Timer_advance(&self->timer, 1.0f);
    u8 *data = self->data;
    FIELD(data, f32, 0x2CC) = -2.8f;
    if (!self->state) {
        if (Timer_get(&self->timer) > 0.2f) {
            u8 *data = self->data;
            (*(void (***)(void *, int))(data + 0x218))[0](data + 0x218, 1);
            self->state = 1;
        }
    } else if (self->state == 1 && Timer_get((f32 *)(data + 0x230)) > 0.1f) {
        u8 *data = self->data;
        f32 zero = 0.0f;
        FIELD(data, f32, 0x2CC) = zero;
        (*(void (***)(void *, int))(data + 0x218))[0](data + 0x218, 0);
        u8 *p = self->data;
        {
            const Name &key = Octaword_fromText(D_0071C888);
            Handle id;
            u128 pos = getPlayerPosition();

            Vec dir = randomDirectionInSpace();
            Vec v = __builtin_mips5900_vmulf(15, dir, 5.0f, dir);
            Vec sum = __builtin_mips5900_vadd(15, (Vec)pos, v, v);
            u128 at = Vector_withHeight((u128)sum, simd_getY(FIELD(p, Vec, 0xE0)));
            effects_playAt(&id, &key, at);
            if (EffectHandle_isAlive(&id)) {
                u8 *object = (u8 *)EffectHandle_placement(&id.index);
                FIELD(object, s128, 0x40) = simd_Vector_make(1.0f, 1.0f, 1.0f, 0.8f);
            }
        }
        notify(self, zero);
    }
}
}
