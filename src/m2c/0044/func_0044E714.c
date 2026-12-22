#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();                       /* extern */
extern M2C_UNK D_006A35D8;
extern s128 D_006BA020;

void *func_0044E714(void) {
    void **temp_v0;

    temp_v0 = func_0041B800(8);
    temp_v0[1] = &D_006BA020;
    temp_v0[0] = &D_006A35D8;
    return temp_v0;
}
