#include "common.h"
#include "m2c_macros.h"

extern f32 D_00697004;

/* Describes a whole motion, from its first frame to the end, that is played at the given speed; a negative one plays
 * backwards. */
void MotionPart_constructWithRate(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) D_00697004;
    M2C_FIELD(arg0, f32 *, 8) = fparg0;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
}
