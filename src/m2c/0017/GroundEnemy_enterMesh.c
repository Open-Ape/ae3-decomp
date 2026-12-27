#include "common.h"
#include "m2c_macros.h"

M2C_UNK GroundBehavior_enterMesh(void *);

/* When appearance is skipped, asks the behavior to start navigation at the puppet's current position. */
void GroundEnemy_enterMesh(void *arg0) {
    GroundBehavior_enterMesh(M2C_FIELD(arg0, void **, 0x70));
}
