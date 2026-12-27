#include "common.h"
#include "m2c_macros.h"

int player_getCharacter(void);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_00712138;
extern M2C_UNK D_00712150;
extern s8 D_00742140;
extern M2C_UNK D_00742150;

/* Gives the name of the effect that shows a hit of the player's gadget, one for the boy and one for the girl. */
void *player_getHitEffect(void) {
    if (D_00742140 == 0) {
        Octaword_fromText(&D_00742150, &D_00712138);
        Octaword_fromText(&D_00742150 + 8, &D_00712150);
        D_00742140 = 1;
    }
    return (player_getCharacter() << 3) + &D_00742150;
}
