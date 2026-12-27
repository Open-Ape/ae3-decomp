#include "common.h"
#include "m2c_macros.h"

M2C_UNK PackDirectory_destruct(void *);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Layout_clear(void *);
M2C_UNK operator_delete(void *);
extern s32 D_00693CCC;

/* Frees the screen with its five layouts and its data directory when the task is removed. */
void mgsSaveScreen_delete(void *arg0) {
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a0_5;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;

    temp_a0 = M2C_FIELD(arg0, void **, 0x548);
    if (temp_a0 != NULL) {
        Layout_clear(temp_a0);
        temp_s0 = M2C_FIELD(arg0, void **, 0x548);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, void **, 0x54C);
    if (temp_a0_2 != NULL) {
        Layout_clear(temp_a0_2);
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x54C);
        if (temp_s0_2 != NULL) {
            Layout_clear(temp_s0_2);
            operator_delete(temp_s0_2);
        }
    }
    temp_a0_3 = M2C_FIELD(arg0, void **, 0x550);
    if (temp_a0_3 != NULL) {
        Layout_clear(temp_a0_3);
        temp_s0_3 = M2C_FIELD(arg0, void **, 0x550);
        if (temp_s0_3 != NULL) {
            Layout_clear(temp_s0_3);
            operator_delete(temp_s0_3);
        }
    }
    temp_a0_4 = M2C_FIELD(arg0, void **, 0x554);
    if (temp_a0_4 != NULL) {
        Layout_clear(temp_a0_4);
        temp_s0_4 = M2C_FIELD(arg0, void **, 0x554);
        if (temp_s0_4 != NULL) {
            Layout_clear(temp_s0_4);
            operator_delete(temp_s0_4);
        }
    }
    temp_a0_5 = M2C_FIELD(arg0, void **, 0x558);
    if (temp_a0_5 != NULL) {
        Layout_clear(temp_a0_5);
        temp_s0_5 = M2C_FIELD(arg0, void **, 0x558);
        if (temp_s0_5 != NULL) {
            Layout_clear(temp_s0_5);
            operator_delete(temp_s0_5);
        }
    }
    temp_s0_6 = M2C_FIELD(arg0, void **, 0x540);
    if (temp_s0_6 != NULL) {
        PackDirectory_destruct(temp_s0_6);
        operator_delete(temp_s0_6);
    }
    D_00693CCC = 0;
    operator_delete(arg0);
}
