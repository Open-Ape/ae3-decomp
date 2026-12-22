#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006AE568;
extern M2C_UNK D_006AFEC0;

void func_0052A704(M2C_UNK **arg0) {
    void **temp_t6;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFEC0;
    temp_t6 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 8)(temp_t6);
        temp_t7 = M2C_FIELD(arg0, void ***, 8);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 0x24)(temp_t7);
        }
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE568;
    func_0041A3B0(arg0);
}
