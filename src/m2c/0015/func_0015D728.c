#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_0049BDAC();                   /* extern */
void func_0015D850();                     /* static */
M2C_UNK *(***func_0015DCDC(s32 **arg0, s32 arg1))(M2C_UNK); /* static */
extern void **(***D_0063D564)(M2C_UNK);

void func_0015D728(void *arg0) {
    M2C_UNK *temp_s0_2;
    M2C_UNK *temp_t6;
    s32 temp_t7;
    void **temp_s0;

    if (M2C_FIELD(arg0, s32 *, 0x4C) != 0) {
        temp_t6 = M2C_FIELD(arg0, M2C_UNK **, 0x48);
        temp_s0 = M2C_FIELD(temp_t6, void ***, 0x28);
        if (temp_s0 != NULL) {
            M2C_FIELD(temp_t6, void ***, 0x28) = NULL;
            M2C_FIELD(*temp_s0, void (**)(void **), 4)(temp_s0);
            M2C_FIELD(*temp_s0, void (**)(void **), 0xC)(temp_s0);
        }
        M2C_FIELD(arg0, s8 *, 0x40) = 0;
        M2C_FIELD(arg0, s8 *, 0x41) = 0;
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x4C);
        if (temp_t7 != 0) {
            temp_s0_2 = M2C_FIELD(arg0, M2C_UNK **, 0x48);
            if (temp_s0_2 == (M2C_UNK *)temp_t7) {
                func_0015D850(arg0);
            } else {
                M2C_FIELD(arg0, M2C_UNK **, 0x48) = (M2C_UNK *) M2C_FIELD(temp_s0_2, M2C_UNK **, 0x2C);
                if (temp_s0_2 != NULL) {
                    func_0049BDAC(temp_s0_2);
                    func_0041A3B0(temp_s0_2);
                }
            
            }
        }
    }
}
