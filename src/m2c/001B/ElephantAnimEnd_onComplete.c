#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* When an elephant animation finishes, forwards its result and the elephant to the selected continuation, if any. */
void ElephantAnimEnd_onComplete(void *arg0, s32 arg1) {
    void (***temp_t7)(void *, s32, s32);

    temp_t7 = M2C_FIELD(arg0, void (****)(void *, s32, s32), 8);
    if (temp_t7 != NULL) {
        (**temp_t7)(temp_t7, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
