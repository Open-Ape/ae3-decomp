#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00164A40();                   /* extern */
M2C_UNK func_001657A0();                            /* extern */
M2C_UNK func_0016D71C();                     /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK *(***func_0015DCDC(s32 **arg0, s32 arg1))(M2C_UNK); /* static */
void func_0015F994();                  /* static */
extern void **(***D_0063D564)(M2C_UNK);
extern void **D_0063D568;
extern M2C_UNK *D_0063D56C;
extern M2C_UNK *D_0063D570;
extern s8 D_0063D584;

s32 func_0015DE04(void) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;

    temp_s0 = D_0063D570;
    if (temp_s0 != NULL) {
        func_00164A40(temp_s0);
        func_0041A3B0(temp_s0);
        D_0063D570 = NULL;
    }
    temp_s0_2 = D_0063D56C;
    if (temp_s0_2 != NULL) {
        func_0015F994(temp_s0_2);
        func_0041A3B0(temp_s0_2);
        D_0063D56C = NULL;
    }
    if (D_0063D568 != NULL) {
        func_0016D71C(D_0063D568);
        if (D_0063D568 != NULL) {
            M2C_FIELD(*D_0063D568, void (**)(void **), 4)(D_0063D568);
        }
        D_0063D568 = NULL;
    }
    func_001657A0();
    D_0063D584 = 0;
    return 0;
}
