#include "common.h"

typedef struct { s128 first, second; } Name;
extern void ScrollConsole_print(void *, const char *, ...);
extern void SoundEffect_stop(void *, s32);
extern void *SoundEffect_getName(void *, void ****);
extern s32 SHandle_h2p(s32);
extern s32 SHandle_isAlive(s32);
extern s32 D_00697F90;
extern Name D_00714300;
extern char D_00714320[], D_00714340[];

/* Stops a sound effect by its handle if it still exists and notes it for the developers; the second value only matters
 * for sounds with a place. */
void sound_stop(s32 id, u8 mode)
{
    if (SHandle_isAlive(id) & 0xFF) {
        Name current, other;
        SoundEffect_getName(&current, (void ****)SHandle_h2p(id));
        /* matching device: preserve the second local name copy before the lookup. */
        other = D_00714300;
        SoundEffect_stop((void *)SHandle_h2p(id), mode);
        ScrollConsole_print((void *)SHandle_h2p(D_00697F90), D_00714320, id);
    } else {
        ScrollConsole_print((void *)SHandle_h2p(D_00697F90), D_00714340, id);
    }
}
