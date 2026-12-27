#include "common.h"

extern s32 D_00697F8C;
void playerVoice_load(s32 a);

/* Switches the voice of the player to the boy and loads it if necessary; called when a game is continued or a
 * character is chosen. */
void playerVoice_useBoy(void)
{
    s32 old = D_00697F8C;
    D_00697F8C = 1;
    if (old != 1) {
        playerVoice_load(1);
    }
}
