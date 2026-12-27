#include "common.h"

/* Brings the time back into the range from zero to the limit, for motions that repeat. */
void Timer_wrap(f32 *arg0, f32 fparg0) {
    f32 temp_f0;
    f32 temp_f1;

    temp_f0 = *arg0;
    if (fparg0 < temp_f0) {
        *arg0 = temp_f0 - fparg0;
    }
    temp_f1 = *arg0;
    if (temp_f1 < 0.0f) {
        *arg0 = temp_f1 + fparg0;
    }
}
