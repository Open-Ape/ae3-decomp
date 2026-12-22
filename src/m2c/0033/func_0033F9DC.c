#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00325514(void *, f32);                 /* extern */
void *func_0033F144(void *);                        /* extern */

void func_0033F9DC(void *arg0, f32 fparg0) {
    void *temp_v0;

    temp_v0 = func_0033F144(M2C_FIELD(arg0, void **, 4));
    if (temp_v0 != NULL) {
        func_00325514(temp_v0, fparg0);
    }
}
