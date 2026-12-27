/* matching device: -mvu0-use-vf1-vf31 enables the VU0 blend and position offset. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };

/* Layouts inferred from the calls, copies and field accesses. Names are guesses. */
struct Sample { s128 value[7]; };
struct Track { void (**table)(Track *, const Sample *); };
struct Chain {
    u8 pad0[0x130];
    f32 duration;
    u8 pad134[0x30];
    f32 settleTime;
    f32 endTime;
    u8 pad16C[0xA];
    bool audible;
    bool pinned;
    u8 pad178[8];
    s128 start;
    u8 pad190[0x60];
    s128 end;
    u8 pad200[0xF0];
    Track track;
    u8 pad2F4[0xC];
    Sample last;
};
struct EntityState {
    const void *table;
    u8 pad4[0x3C];
    f32 timer;
    bool active;
    u8 pad45[0xB];
};
struct VThrowingState {
    u8 pad0[0x14];
    Chain *owner;
    u8 pad18[0x28];
    f32 ratio;
    f32 timer;
    bool started;
};

extern "C" {
extern void *D_00699A00;
extern const Name D_0071C270; /* Mech_PunchGar_Normal_Shoot */
extern const Name D_0071C290; /* Mech_PunchGar_Guide_Hit */
extern const char D_0071C2B0[]; /* rope.se_fire_tune */
extern const char D_0071C230[]; /* VWaitingForTouchState */
extern const char Rope_VWaitingForTouchState_vtable[];
s32 sound_play(const Name &);
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
s32 TrapConfig_getInteger(void *, const char *);
void SoundEffect_setPitch(void *, s32);
void Timer_advance(f32 *, f32);
f32 Timer_clamp(f32 *, f32, f32);
f32 Timer_get(f32 *);
void Timer_set(f32 *, f32);
f32 fastSin(f32);
void RopeEntity_simulatePoints(Chain *);
void RopeEntity_easePointsToSegments(Chain *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(EntityState *, const Name &);
void EntityState_changeTo(VThrowingState *, EntityState *);
}

/* matching device: s128 values keep the blended position in a general register across the sine call. */
static inline s128 blend(s128 a, s128 b, f32 t)
{
    Vec x = __builtin_mips5900_vmulf(15, (Vec)a, 1.0f - t, (Vec)a);
    Vec y = __builtin_mips5900_vmulf(15, (Vec)b, t, (Vec)b);
    x = __builtin_mips5900_vadd(15, x, y, x);
    return (s128)x;
}

static inline void setEnd(Chain *owner, s128 position)
{
    Sample s;
    s.value[0] = owner->last.value[0];
    s.value[1] = owner->last.value[1];
    s.value[2] = owner->last.value[2];
    s.value[3] = owner->last.value[3];
    s.value[4] = owner->last.value[4];
    s.value[5] = owner->last.value[5];
    s.value[6] = owner->last.value[6];
    s.value[0] = position;
    owner->track.table[0](&owner->track, &s);
}

extern "C" void VThrowingState_onUpdate(VThrowingState *self)
{
    if (!self->started) {
        if (self->owner->audible) {
            Name name = D_0071C270;
            s32 handle = sound_play(name);
            if ((u8)SHandle_isAlive(handle)) {
                void *sound = SHandle_h2p(handle);
                SoundEffect_setPitch(sound, TrapConfig_getInteger(D_00699A00, D_0071C2B0));
            }
            name = D_0071C290;
            handle = sound_play(name);
            if ((u8)SHandle_isAlive(handle))
                SoundEffect_setPitch(SHandle_h2p(handle), 500);
        }
        self->started = true;
    }
    Timer_advance(&self->timer, 1.0f);
    f32 duration = self->owner->duration;
    Timer_advance(&self->ratio, 1.0f / duration);
    Timer_clamp(&self->ratio, 0.0f, 1.0f);
    Chain *chain = self->owner;
    s128 base = blend(chain->start, chain->end, Timer_get(&self->ratio));
    Vec lift = (Vec)m2c_ee_vec4_bits(0.0f, fastSin(self->ratio * 3.1415927f) * 40.0f, 0.0f, 0.0f);
    Vec from = (Vec)base;
    Vec position = __builtin_mips5900_vadd(15, from, lift, from);
    if (self->owner->pinned)
        setEnd(self->owner, self->owner->end);
    else
        setEnd(self->owner, (s128)position);
    f32 time = Timer_get(&self->timer);
    Chain *owner = self->owner;
    if (time < duration + owner->settleTime) {
        for (s32 i = 0; i < 3; ++i)
            RopeEntity_simulatePoints(self->owner);
    } else {
        RopeEntity_easePointsToSegments(owner);
        if (Timer_get(&self->timer) > duration + self->owner->endTime) {
            EntityState *next = (EntityState *)::operator new(sizeof(EntityState));
            Name name;
            Octaword_fromText(&name, D_0071C230);
            EntityState_construct_base(next, name);
            next->table = Rope_VWaitingForTouchState_vtable;
            Timer_set(&next->timer, 0.0f);
            next->active = false;
            EntityState_changeTo(self, next);
        }
    }
}
