#include "common.h"

typedef struct { const char *text[8]; } Texts;
extern const Texts D_007129C8;
int player_getCostume(void);
void PlayerEffects_playSound(void *, const char *);

/* Plays an extra sound as the monkey disappears if the current costume has a sound assigned. */
void CatchTarget_Monkey_onSendOff(u8 *self)
{
    Texts names = D_007129C8;
    if (player_getCostume()) {
        const char *value = names.text[player_getCostume()];
        if (value)
            PlayerEffects_playSound(*(u8 **)(self + 0x6C) + 0x3D0, value);
    }
}
