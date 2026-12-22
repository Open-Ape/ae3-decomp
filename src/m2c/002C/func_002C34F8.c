#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_0038D4FC(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
extern s32 D_00693A20;

void func_002C34F8(void *arg0) {
    void *temp_s0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x28);
    if (temp_t7 != NULL) {
        func_0038D4FC(temp_t7);
        temp_s0 = M2C_FIELD(arg0, void **, 0x28);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    D_00693A20 = ((D_00693A20 ^ (s32) arg0) == 0) ? 0 : D_00693A20;
    func_0041A3B0(arg0);
}
