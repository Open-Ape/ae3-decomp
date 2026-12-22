#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_00351358();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B1C90;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1C90;
    func_00351358();
    temp_t7 = M2C_FIELD(arg0, void ***, 0x2C);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_00324648(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_003246A8(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00324708(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
