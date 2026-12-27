#include "quadword_pair.h"

extern const QuadwordPair D_006FA6D0;
void MGSItem_create(s128, QuadwordPair, s32, s32);
extern const QuadwordPair D_006FA6F0;
extern const QuadwordPair D_006FA710;
extern const QuadwordPair D_006FA730;
extern const QuadwordPair D_006FA770;
extern const QuadwordPair D_006FA790;
extern const QuadwordPair D_006FA7B0;
extern const QuadwordPair D_006FA7D0;

/* Lays bullets on the ground that can be taken once; worth 15 shots. */
void MGSItem_createBullet(s128 position) {
    MGSItem_create(position, COPY_QUADWORD_PAIR(D_006FA6D0), 1, 0);
}

/* Lays grenades on the ground that can be taken once; worth three pieces. */
void MGSItem_createGrenade(s128 position) {
    MGSItem_create(position, COPY_QUADWORD_PAIR(D_006FA6F0), 2, 0);
}

/* Lays bombs on the ground that can be taken once; worth three pieces. */
void MGSItem_createBomb(s128 position) {
    MGSItem_create(position, COPY_QUADWORD_PAIR(D_006FA710), 3, 0);
}

/* Lays a ration on the ground that can be taken once and gives health. */
void MGSItem_createRation(s128 position) {
    MGSItem_create(position, COPY_QUADWORD_PAIR(D_006FA730), 4, 0);
}

/* Lays bullets on the ground that appear again when the player has no shots left. */
void MGSItem_createBulletRespawn(s128 position) {
    MGSItem_create(position, COPY_QUADWORD_PAIR(D_006FA770), 1, 1);
}

/* Lays grenades on the ground that appear again when the player has none left. */
void MGSItem_createGrenadeRespawn(s128 position) {
    MGSItem_create(position, COPY_QUADWORD_PAIR(D_006FA790), 2, 1);
}

/* Lays bombs on the ground that appear again when the player has none left. */
void MGSItem_createBombRespawn(s128 position) {
    MGSItem_create(position, COPY_QUADWORD_PAIR(D_006FA7B0), 3, 1);
}

/* Lays a ration on the ground that appears again when the health of the player is below 3. */
void MGSItem_createRationRespawn(s128 position) {
    MGSItem_create(position, COPY_QUADWORD_PAIR(D_006FA7D0), 4, 1);
}
