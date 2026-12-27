#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Sets the running motion to a time in seconds of real play; used to skip or repeat a part of the motion. */
void MonkeyMotion_setTime(void *arg0, f32 fparg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 *, 0x100) = (f32) (fparg0 * M2C_FIELD(arg0, f32 *, 0x20));
}
