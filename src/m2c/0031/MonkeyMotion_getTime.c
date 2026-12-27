#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Gives how long the motion has been playing, in seconds of real play. */
f32 MonkeyMotion_getTime(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 *, 0x100) * M2C_FIELD(arg0, f32 *, 0x24);
}
