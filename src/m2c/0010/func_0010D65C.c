#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_0010D8B8();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern u8 D_00630274;
extern M2C_UNK D_006A3510;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A3510;
    if ((M2C_FIELD(arg0, u8 *, 0x39) != 0) || (D_00630274 != 0)) {
        func_0010D8B8();
    }
    func_0010C83C(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0010D5B4(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0010D608(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0010D65C(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
