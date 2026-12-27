#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Sets how high above the player's place the eye of the scope view is, in units of the game. */
void ScopeCameraInterface_setEyeHeight(void *arg0, f32 fparg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0x42C) = fparg0;
}
