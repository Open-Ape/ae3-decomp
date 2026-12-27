#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct { u8 pad[0x4C0]; u128 value; } Table;

extern const char D_00711D68[];
extern const char D_00711D80[];
void Octaword_fromText(Name *, const char *);
void effects_playAt(u16 *, const Name *, u128);
void *EffectHandle_playback(u16 *);
void PlayerEffects_playSoundAtBody(void *, const char *);

/* Shows a little dust at one of the player's joints and plays the sound of hands that take hold of something. */
void PlayerEffects_playGrab(Table **self, s32 index)
{
    u16 ref[8];
    Name key;
    u8 * base = (u8 *)*self;
    u32 offset = (u32)index * 0x40;
    base += offset;
    u128 value = ((Table *)base)->value;

    Octaword_fromText(&key, D_00711D68);
    effects_playAt(ref, &key, value);
    ((u8 *)EffectHandle_playback(ref))[1] = 1;
    PlayerEffects_playSoundAtBody(self, D_00711D80);
}
