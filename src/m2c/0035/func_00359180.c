#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00358DC8(s8 *);                        /* extern */
extern s8 *D_00697D28;

void func_00359180(void) {
    if (D_00697D28 != NULL) {
        func_00358DC8(D_00697D28);
    }
}
