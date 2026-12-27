#include "common.h"
#include "m2c_macros.h"

extern f32 D_00697004;

/* Copy for derived classes of the constructor that takes the whole motion at a given speed. */
void MotionPart_constructWithRate_base(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) D_00697004;
    M2C_FIELD(arg0, f32 *, 8) = fparg0;
    M2C_FIELD(arg0, f32 *, 4) = 99999.0f;
}
