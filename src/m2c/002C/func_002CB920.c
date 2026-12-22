#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024025C(s32);                         /* extern */
M2C_UNK func_00240640();                            /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_0038D4FC(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */

void func_002CB920(void *arg0) {
    s32 temp_t7_3;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_t7;
    void *temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, void **, 0x184);
    if (temp_t7 != NULL) {
        func_0038D4FC(temp_t7);
        temp_s0 = M2C_FIELD(arg0, void **, 0x184);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    temp_t7_2 = M2C_FIELD(arg0, void **, 0x188);
    if (temp_t7_2 != NULL) {
        func_0038D4FC(temp_t7_2);
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x188);
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
    }
    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x180);
    if (temp_t7_3 != 0) {
        func_0024025C(temp_t7_3);
    }
    func_00240640();
    func_0041A3B0(arg0);
}
