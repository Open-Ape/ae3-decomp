#include "common.h"
#include "voice_line.h"

int player_getCharacter(void);
int player_getCostume(void);
void PlayerEffects_say(void *, s32);
extern s8 D_00697648[];

/* Requests a costume voice line, using the alternate line only if the player and costume combination supports it. */
void PlayerEffects_sayCostumeLine(void *p, s32 flag)
{
    if (!flag) {
        PlayerEffects_say(p, VOICE_LINE(42));
    } else {
        int row = player_getCharacter();
        int col = player_getCostume();
        if (D_00697648[row * 8 + col])
            PlayerEffects_say(p, VOICE_LINE(43));
    }
}
