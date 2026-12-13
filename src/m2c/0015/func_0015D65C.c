#include "common.h"
#include "m2c_macros.h"

void func_0015D65C(void *arg0, void **(***arg1)(void *)) {
    void **(***var_s0)(void *);
    void **temp_t7;
    void *var_s1;

    var_s0 = arg1;
    var_s1 = arg0;
    temp_t7 = M2C_FIELD(arg0, void ***, 0x50);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
    M2C_FIELD(var_s1, void ***, 0x50) = (**var_s0)(var_s0);
}
