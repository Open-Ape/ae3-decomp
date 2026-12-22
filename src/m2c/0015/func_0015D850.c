#include "common.h"
#include "m2c_macros.h"

void func_0015D8E0();                  /* static */
M2C_UNK *(***func_0015DCDC(s32 **arg0, s32 arg1))(M2C_UNK); /* static */
extern void **(***D_0063D564)(M2C_UNK);
extern M2C_UNK D_00731270;

void func_0015D850(void *arg0) {
    void **temp_s0;

    if (M2C_FIELD(arg0, s32 *, 0x48) != 0) {
        temp_s0 = M2C_FIELD(arg0, void ***, 0x50);
        if (temp_s0 != NULL) {
            M2C_FIELD(arg0, void ***, 0x50) = NULL;
            M2C_FIELD(*temp_s0, void (**)(void **), 4)(temp_s0);
            M2C_FIELD(*temp_s0, void (**)(void **), 0xC)(temp_s0);
        }
        if (M2C_FIELD(arg0, s32 *, 0x48) != 0) {
            func_0015D8E0(&D_00731270);
        }
    }
}
