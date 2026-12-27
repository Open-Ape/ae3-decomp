#include "common.h"
#include "m2c_macros.h"

int player_getCharacter(void);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_00712168;
extern M2C_UNK D_00712180;
extern s8 D_00742190;
extern M2C_UNK D_007421A0;

/* Gives the name of the effect that marks the place of a club that a monkey has taken away. */
void *club_getLostEffect(void) {
    if (D_00742190 == 0) {
        Octaword_fromText(&D_007421A0, &D_00712168);
        Octaword_fromText(&D_007421A0 + 8, &D_00712180);
        D_00742190 = 1;
    }
    return (player_getCharacter() << 3) + &D_007421A0;
}
