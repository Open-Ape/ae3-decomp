#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Sets the scope's rotation speed in radians per second when a rotate command arrives. */
void enemy_Scope_setRotationSpeed(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x54) = fparg0;
}
