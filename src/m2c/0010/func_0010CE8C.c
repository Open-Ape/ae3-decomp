#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010C83C(void *);                      /* extern */
M2C_UNK func_0010CFFC();                            /* extern */
s32 *func_0016533C(void *);                         /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_0041A3B0(s64);                         /* extern */
extern u8 D_00630274;
extern M2C_UNK D_006A3530;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A3530;
    var_s0 = arg0;
    if ((M2C_FIELD(arg0, u8 *, 0x39) != 0) || (D_00630274 != 0)) {
        func_0010CFFC();
    } else {
        *func_0016533C(arg0 + 0xD0) = 0;
    }
    func_0010C83C(var_s0);
    if (release)
        func_0041A3B0((s64) var_s0);
}

void func_0010CDC4(void *arg0) {
    destroy(arg0, 0);
}

void func_0010CE28(void *arg0) {
    destroy(arg0, 0);
}

void func_0010CE8C(void *arg0) {
    destroy(arg0, 1);
}
