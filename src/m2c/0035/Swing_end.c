#include "common.h"
#include "m2c_macros.h"

void HitList_deleteOfAttacker(s32, s32);
M2C_UNK Trail_destruct();
extern s32 currentPlayer;
extern s32 D_00697CF8;

/* Ends a swing: removes the trail and all hit tests of the player that are still under way. */
void Swing_end(s32 arg0) {
    Trail_destruct(arg0 + 0x10);
    s32 b = currentPlayer;
    s32 a = D_00697CF8;
    HitList_deleteOfAttacker(a, b);
    return;
}
