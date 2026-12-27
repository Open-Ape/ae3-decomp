#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Layout_clear(void *);
M2C_UNK operator_delete(void *);
extern s32 D_00693A18;

/* Frees the hint screen with its five layouts when its task is removed. */
void mgsHintScreen_delete(void *arg0) {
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

    temp_a0 = M2C_FIELD(arg0, void **, 0x184);
    if (temp_a0 != NULL) {
        Layout_clear(temp_a0);
        temp_s0 = M2C_FIELD(arg0, void **, 0x184);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, void **, 0x188);
    if (temp_a0_2 != NULL) {
        Layout_clear(temp_a0_2);
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x188);
        if (temp_s0_2 != NULL) {
            Layout_clear(temp_s0_2);
            operator_delete(temp_s0_2);
        }
    }
    temp_a0_3 = M2C_FIELD(arg0, void **, 0x18C);
    if (temp_a0_3 != NULL) {
        Layout_clear(temp_a0_3);
        temp_s0_3 = M2C_FIELD(arg0, void **, 0x18C);
        if (temp_s0_3 != NULL) {
            Layout_clear(temp_s0_3);
            operator_delete(temp_s0_3);
        }
    }
    temp_a0_4 = M2C_FIELD(arg0, void **, 0x190);
    if (temp_a0_4 != NULL) {
        Layout_clear(temp_a0_4);
        temp_s0_4 = M2C_FIELD(arg0, void **, 0x190);
        if (temp_s0_4 != NULL) {
            Layout_clear(temp_s0_4);
            operator_delete(temp_s0_4);
        }
    }
    temp_a0_5 = M2C_FIELD(arg0, void **, 0x194);
    if (temp_a0_5 != NULL) {
        Layout_clear(temp_a0_5);
        temp_s0_5 = M2C_FIELD(arg0, void **, 0x194);
        if (temp_s0_5 != NULL) {
            Layout_clear(temp_s0_5);
            operator_delete(temp_s0_5);
        }
    }
    D_00693A18 = 0;
    operator_delete(arg0);
}
