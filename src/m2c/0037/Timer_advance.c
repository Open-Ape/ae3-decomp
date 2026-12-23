#include "common.h"

extern f32 D_00635488;

void Timer_advance(f32 *arg0, f32 fparg0) {
    *arg0 += D_00635488 * fparg0;
}
