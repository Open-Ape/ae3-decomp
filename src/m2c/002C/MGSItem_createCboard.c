#include "quadword_pair.h"

extern const QuadwordPair D_006FA750;
extern s32 D_00693A4C;
void MGSItem_create(s128, QuadwordPair, s32, s32);

/* Lays the cardboard box on the ground, unless the player has it already. */
void MGSItem_createCboard(s128 position) {
    if (!(D_00693A4C & 1)) {
        MGSItem_create(position, COPY_QUADWORD_PAIR(D_006FA750), 5, 0);
    }
}
