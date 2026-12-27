#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Puppet_update(void *);

/* Advances the puppet once when the basic state begins. */
s32 GroundBehavior_enterBasic(GroundBehavior *self) {
    Puppet_update(M2C_FIELD(self->actor, void **, 0x14));
    return 0;
}
