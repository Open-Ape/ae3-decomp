#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033C314();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_005A3DA8();                         /* extern */
extern M2C_UNK D_006B3330;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *temp_s0;
    void *temp_s0_2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3330;
    func_0041A3B0(M2C_FIELD(arg0, void **, 0x10));
    temp_s0 = M2C_FIELD(arg0, void **, 0xC);
    if (temp_s0 != NULL) {
        func_005A3DA8(temp_s0 + 0x20);
        func_0041A3B0(temp_s0);
    }
    func_0033C314(arg0);
    temp_s0_2 = M2C_FIELD(arg0, void **, 4);
    if (temp_s0_2 != NULL) {
        func_0033A1D0(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    if (release)
        func_0041A3B0(arg0);
}

void func_0033C1B8(void *arg0) {
    destroy(arg0, 0);
}

void func_0033C234(void *arg0) {
    destroy(arg0, 1);
}
