#ifndef GAME_ENEMIES_ENEMY_MATRIX_H
#define GAME_ENEMIES_ENEMY_MATRIX_H

/* Matrices of the enemies: how a model, one of its nodes or an effect stands in space. */

#include "game/types.h"

struct EnemyMatrix {
    simd::Vector row[4];                /* three axes and the position */
    EnemyMatrix() throw();              /* does nothing */
};

#endif
