#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00344728(void *);                      /* extern */
M2C_UNK func_00351358(M2C_UNK **);                  /* extern */
M2C_UNK func_00381810(s32);                         /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B3710;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    s32 temp_t6;
    void *temp_t6_2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3710;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_t6 != 0) {
        func_00381810(temp_t6);
    }
    temp_t6_2 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_t6_2, s8 *, 0x478) = 1;
    func_00344728(temp_t6_2);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_005ACA10(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_005ACA78(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
