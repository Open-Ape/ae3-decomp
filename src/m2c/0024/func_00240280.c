#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_004FDEF4(void *);                      /* extern */
extern void *D_006490CC;

void func_00240280(void) {
    void *temp_v0;

    if (D_006490CC == NULL) {
        temp_v0 = func_0041B800(0x60);
        func_004FDEF4(temp_v0);
        D_006490CC = temp_v0;
    }
}
