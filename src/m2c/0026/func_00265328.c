#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00263D20(void *, f32);                  /* extern */
extern M2C_UNK **D_006496D8;

void func_00265328(f32 argf0) {
    if (D_006496D8 != NULL) {
        func_00263D20(D_006496D8, argf0);
    }
}
