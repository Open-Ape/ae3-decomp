#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_00513310(void *);                      /* extern */
M2C_UNK func_00513388(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_006496D8;

void func_00266C24(void) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s1;
    void *temp_v0;

    temp_s1 = D_006496D8;
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK ***, 0xA4);
    if (temp_s0 != NULL) {
        func_00513388(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_v0 = func_0041B800(0x50);
    func_00513310(temp_v0);
    M2C_FIELD(temp_s1, void **, 0xA4) = temp_v0;
}
