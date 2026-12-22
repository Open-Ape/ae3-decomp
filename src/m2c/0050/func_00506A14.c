#include "common.h"
#include "m2c_macros.h"

void *func_005079D0();        /* static */
extern M2C_UNK D_006AF088;

typedef struct S506 { void *vt; u8 f4; u8 f5; u8 f6; } S506;
void *func_00506A14(void *arg0, S506 *arg1) {
    if (arg1 != NULL) {
        arg1->f4 = 1;
        arg1->f5 = 1;
        arg1->f6 = 0;
        arg1->vt = &D_006AF088;
        func_005079D0(arg1, arg0);
        return arg1;
    }
    return NULL;
}
