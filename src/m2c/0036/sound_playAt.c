/* The 32-byte Name is passed indirectly. The lookup and queue insertion reuse the same temporary. */
#include "common.h"

typedef struct { s128 a, b; } Name;
extern void *D_00697D4C;
u8 soundFilter_isAllMuted(void);
_Bool soundFilter_wasJustPlayed(Name *);
s32 SHandle_none(void);
void soundFilter_remember(Name *);
s32 SoundEffectManager_playAt(void *, const Name *, s128, s32, u8, u8, f32);

s32 sound_playAt(const Name *name, s128 pos, s32 arg2, s32 arg3,
                  u8 arg4, s32 arg5, u8 arg6, f32 volume) {
    Name tmp;
    if (soundFilter_isAllMuted() || (tmp = *name, soundFilter_wasJustPlayed(&tmp))) {
        return SHandle_none();
    } else {
        tmp = *name;
        soundFilter_remember(&tmp);
        Name copy = *name;
        return SoundEffectManager_playAt(D_00697D4C, &copy, pos, arg5, arg4, arg6, volume);
    }
}
