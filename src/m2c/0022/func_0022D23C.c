#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(s128 *, void *);

void *func_0022CBC4(void *, s32);
s128 *func_0022D23C(s128 *arg0, M2C_UNK *arg1) {
    s128 *var_s0;

    var_s0 = arg0;
    Octaword_fromText(var_s0, func_0022CBC4(arg1, 0));
    return var_s0;
}
