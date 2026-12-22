#include "common.h"
#include "m2c_macros.h"

void func_00281288(void *arg0) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 0x48);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 8)(temp_t7);
    }
    func_0027ECC0(M2C_FIELD(arg0, void **, 0x50));
}
