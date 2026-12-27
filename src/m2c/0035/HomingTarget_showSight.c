#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;
/* The returned pair of halfwords appears to be a handle. */
typedef struct { u16 x, y; } Handle;
typedef struct { s32 first, second; Words *position; } Data;

extern const Name D_00713710;
extern u8 D_00713730[], D_00713740[];
s32 EffectHandle_isAlive(Handle *);
void EffectHandle_remove(u16 *);
Data *EffectHandle_following(u16 *);
void EffectHandle_setDepthShift(u16 *, f32);
Handle *effects_playAt(Handle *, Name *, Words);
void Octaword_fromText(Name *, u8 *);
s32 sound_play(const Name *);

/* Shows the sight on a marked enemy, with a flash and a sound when it is new, or takes it away. */
void HomingTarget_showSight(u8 *self, u8 enable)
{
    Handle *handle = (Handle *)(self + 0x6C);
    self[0x74] = enable;
    u16 *ref = &handle->x;
    /* matching device: keep a second handle pointer across the two lookups. */
    asm("" : "+r"(ref));

    if (enable) {
        if (!EffectHandle_isAlive(handle)) {
            Handle result;
            Name name;
            Words *position = (Words *)(self + 0x20);

            Octaword_fromText(&name, D_00713730);
            effects_playAt(&result, &name, *position);
            *handle = result;

            Data *data = EffectHandle_following(ref);
            data->second = 0;
            data->first = -1;
            EffectHandle_following(ref)->position = position;
            EffectHandle_setDepthShift(ref, 6.0f);

            Octaword_fromText(&name, D_00713740);
            effects_playAt(&result, &name, *position);
            name = D_00713710;
            sound_play(&name);
            *(s32 *)(self + 0x70) = 0;
        }
    } else if (EffectHandle_isAlive(handle)) {
        EffectHandle_remove(&handle->x);
    }
}
