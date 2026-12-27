#include "common.h"

extern s32 D_00697F8C;
void playerVoice_load(s32 a);




/* Switches the voice of the player to the girl and loads it if necessary; called when a game is continued or a
 * character is chosen. */
void playerVoice_useGirl(void)
{
    s32 old = D_00697F8C;
    D_00697F8C = 2;
    if (old != 2) {
        playerVoice_load(2);
    }
}
