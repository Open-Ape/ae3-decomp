#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_clear();
M2C_UNK operator_delete();

/* Frees the background pictures of the pause menu of Mesal Gear Solid. */
void mgsPauseBackground_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_s0_3;
    M2C_UNK **temp_t7;
    M2C_UNK **temp_t7_2;
    M2C_UNK **temp_t7_3;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0x34);
    if (temp_t7 != NULL) {
        Layout_clear(temp_t7);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x34);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    temp_t7_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x38);
    if (temp_t7_2 != NULL) {
        Layout_clear(temp_t7_2);
        temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x38);
        if (temp_s0_2 != NULL) {
            Layout_clear(temp_s0_2);
            operator_delete(temp_s0_2);
        }
    }
    temp_t7_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x3C);
    if (temp_t7_3 != NULL) {
        Layout_clear(temp_t7_3);
        temp_s0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x3C);
        if (temp_s0_3 != NULL) {
            Layout_clear(temp_s0_3);
            operator_delete(temp_s0_3);
        }
    }
    operator_delete(arg0);
}
