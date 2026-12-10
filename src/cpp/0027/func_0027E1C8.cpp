#include "common.h"
#include "placeholder.h"
#include "mmi.h"

extern s128 D_006EDA90;

extern "C" void func_0027E1C8(u8 *arg0, s128 arg1, s128 arg2) {
    if (EQ128(arg1, D_006EDA90) != 0) {
        FIELD(arg0, s128, 0x10) = arg2;
    }
}
