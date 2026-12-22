#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK func_0049EA94;
extern M2C_UNK func_0049EAA8;
extern M2C_UNK func_0049EAB0;
extern M2C_UNK func_0049EAB8;
extern M2C_UNK func_0049EAC4;

s32 func_001650E8(s32 arg0) {
    if (arg0 != &func_0049EAA8) {
        if (arg0 != &func_0049EA94) {
            if (arg0 != &func_0049EAB0) {
                if (arg0 != &func_0049EAB8) {
                    return ((arg0 ^ (s32) &func_0049EAC4) != 0) ? 0 : 5;
                }
                return 4;
            }
            return 3;
        }
        return 1;
    }
    return 2;
}
