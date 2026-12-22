#include "common.h"

void func_0037A6FC(f32 *arg0, f32 fparg0) {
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
