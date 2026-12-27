#include "common.h"
#include "m2c_macros.h"

M2C_UNK NavMover_start();
s32 NavGraph_findTriangle();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s32 navGraph_enemies;

/* Attaches the wall listener and starts navigation if the enemy mesh contains the current position. */
void enemy_Butanko_enterMesh(void *arg0) {
    s128 temp_a1;
    s32 temp_v0;
    void *var_s0;

    var_s0 = arg0;
    temp_a1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), s128 *, 0x40);
    temp_v0 = NavGraph_findTriangle(navGraph_enemies, temp_a1);
    if (temp_v0 != 0) {
        M2C_FIELD(var_s0, void **, 0x430) = (void *) (var_s0 + 0x440);
        NavMover_start(var_s0 + 0x3D0, temp_v0, &temp_a1);
    }
}
