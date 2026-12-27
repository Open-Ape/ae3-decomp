/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic and -fforce-addr stages the argument addresses. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

typedef float Vec __attribute__((vector_size(16)));

s128 GroundBehavior_probeGround(void *, Vec *, f32);
s128 NavWalker_move(s32, s128 *);
void Puppet_setPosition(void *, s128 *);
void Puppet_update(void *);
s128 simd_Vector_make(f32, f32, f32, f32);

void *EntityHandle_get(void *);
s32 EntityHandle_isValid(void *);
void zak_gnd_Machine_dispatch(void *, s32);
extern f32 game_pictureTime;
f32 approachValue(f32, f32, f32);

static inline u8 entryReady(void *self)
{
    void *entry = EntityHandle_get(M2C_FIELD(self, void **, 8) + 0x160);
    u32 ok = M2C_FIELD(entry, u32 *, 0x4C) < 2U;
    /* matching device: retain the low-byte test on the comparison result. */
    asm("" : "+r"(ok));
    return (u8)ok;
}

/* The two heights are named fields and not offsets: the compiler then knows that storing one does not change the
   other, which decides the order of the store and the loads after it in the Japanese version. */
typedef struct {
    u8 pad0[0x84];
    f32 goalHeight, height;
} Actor;

/* The model and state fields are inferred from the call sites. */
s32 GroundBehavior_updateHover(GroundBehavior *self, void *context)
{
    s128 input, adjusted;
    Vec diff;
    s128 result, moved;
    void **part;
    void *state, *model;
    s128 pos, shift;

    part = (void **)self->animation;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x28)(part, &self->animation);
    part = (void **)self->link4D4;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, &self->link4D4);
    part = (void **)self->link4E0;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, &self->link4E0);
    part = self->link4EC;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, &self->link4EC);
    part = self->link510;
    M2C_FIELD(*part, s32 (**)(void **, void *), 0x40)(part, &self->link510);
    Puppet_update(M2C_FIELD(self->actor, void **, 0x14));
    void *first = self->actor;
    model = M2C_FIELD(first, void **, 0x14);
    input = M2C_FIELD(model, s128 *, 0x40);
    adjusted = NavWalker_move(M2C_FIELD(first, s32 *, 0x4C), &input);
    Puppet_setPosition(M2C_FIELD(self->actor, void **, 0x14), &adjusted);

    void *second = self->actor;
    f32 h = M2C_FIELD(second, f32 *, 0x88);
    pos = M2C_FIELD(M2C_FIELD(second, void **, 0x14), s128 *, 0x40);
    shift = simd_Vector_make(0.0f, h, 0.0f, 0.0f);
    diff = __builtin_mips5900_vsub(15, (Vec)pos, (Vec)shift, (Vec)pos);
    moved = GroundBehavior_probeGround(self, &diff, 100.0f);
    result = (s128)__builtin_mips5900_vadd(15, (Vec)moved, (Vec)shift, (Vec)moved);
    state = self->actor;
    if (M2C_FIELD(state, _Bool *, 0x90))
        Puppet_setPosition(M2C_FIELD(state, void **, 0x14), &result);

    Actor *current = (Actor *)self->actor;
    current->height = approachValue(current->height, current->goalHeight, game_pictureTime * 10.0f);
    Actor *done = (Actor *)self->actor;

    if (done->height == done->goalHeight) {
#ifdef VERSION_SCPS_15096
        zak_gnd_Machine_dispatch(context, 17);
#else
        if (EntityHandle_isValid((u8 *)done + 0x160) && entryReady(self))
            zak_gnd_Machine_dispatch(context, 11);
        else
            zak_gnd_Machine_dispatch(context, 17);
#endif
    }
    return 0;
}
