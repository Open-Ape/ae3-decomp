#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
f32 func_0036F548(void *, f32, f32);                       /* extern */
extern f32 D_0063D744;
extern M2C_UNK D_00698E48;

void func_00168888(f32 argf0, f32 argf1) {
    D_0063D744 = func_0036F548(&D_00698E48, argf0, argf1);
}
