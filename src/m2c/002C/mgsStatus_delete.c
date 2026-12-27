#include "common.h"
#include "m2c_macros.h"

M2C_UNK spriteLayers_delete();
M2C_UNK Layout_clear();
M2C_UNK operator_delete();
extern void *D_00693A1C;

/* Frees the layouts and sprites of the status display when its task ends. */
void mgsStatus_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_a0;
    M2C_UNK **temp_a0_2;
    M2C_UNK **temp_a0_3;
    M2C_UNK **temp_a0_4;
    M2C_UNK **temp_a0_5;
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_s0_3;
    M2C_UNK **temp_s0_4;
    M2C_UNK **temp_s0_5;

    temp_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A0);
    if (temp_a0 != NULL) {
        Layout_clear(temp_a0);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A0);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A4);
    if (temp_a0_2 != NULL) {
        Layout_clear(temp_a0_2);
        temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A4);
        if (temp_s0_2 != NULL) {
            Layout_clear(temp_s0_2);
            operator_delete(temp_s0_2);
        }
    }
    temp_a0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A8);
    if (temp_a0_3 != NULL) {
        Layout_clear(temp_a0_3);
        temp_s0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x2A8);
        if (temp_s0_3 != NULL) {
            Layout_clear(temp_s0_3);
            operator_delete(temp_s0_3);
        }
    }
    temp_a0_4 = M2C_FIELD(arg0, M2C_UNK ***, 0x2AC);
    if (temp_a0_4 != NULL) {
        Layout_clear(temp_a0_4);
        temp_s0_4 = M2C_FIELD(arg0, M2C_UNK ***, 0x2AC);
        if (temp_s0_4 != NULL) {
            Layout_clear(temp_s0_4);
            operator_delete(temp_s0_4);
        }
    }
    temp_a0_5 = M2C_FIELD(arg0, M2C_UNK ***, 0x2B0);
    if (temp_a0_5 != NULL) {
        Layout_clear(temp_a0_5);
        temp_s0_5 = M2C_FIELD(arg0, M2C_UNK ***, 0x2B0);
        if (temp_s0_5 != NULL) {
            Layout_clear(temp_s0_5);
            operator_delete(temp_s0_5);
        }
    }
    spriteLayers_delete(4);
    D_00693A1C = NULL;
    operator_delete(arg0);
}
