#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Tells others what the player does; the numbers mean the same as for the player of the main game. */
s32 MGSPlayerInterface_getAction(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x700);
}
