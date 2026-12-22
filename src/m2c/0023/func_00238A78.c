#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002440EC();                      /* extern */
M2C_UNK func_0036F178();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_004F2E48();                      /* extern */
extern void *D_006490C0;

void func_00238A78(void) {
    void *temp_s0;
    void *temp_s1;

    temp_s1 = D_006490C0;
    if (temp_s1 == NULL) {
        goto block_4;
    }
    temp_s0 = M2C_FIELD(temp_s1, void **, 4);
    if (temp_s0 == NULL) {
        goto block_3;
    }
    func_0036F178(temp_s0);
    func_0041A3B0(temp_s0);
block_3:
    func_004F2E48(temp_s1 + 8);
    func_002440EC(temp_s1);
    func_0041A3B0(temp_s1);
block_4:
    D_006490C0 = NULL;
    return;
}
