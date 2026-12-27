#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK SoundStream_close(s32);
M2C_UNK Layout_clear(void *);
M2C_UNK operator_delete(void *);
extern s32 D_00693D20;

/* Frees the title menu with its six layouts and stops its music when the task is removed. */
void mgsTitleMenu_delete(void *arg0) {
    s32 temp_a0_6;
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

    temp_a0 = M2C_FIELD(arg0, void **, 0x1B8);
    if (temp_a0 != NULL) {
        Layout_clear(temp_a0);
        temp_s0 = M2C_FIELD(arg0, void **, 0x1B8);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    if (M2C_FIELD(arg0, void **, 0x1B8) != NULL) {
        Layout_clear(M2C_FIELD(arg0, void **, 0x1B4));
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x1B4);
        if (temp_s0_2 != NULL) {
            Layout_clear(temp_s0_2);
            operator_delete(temp_s0_2);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, void **, 0x1BC);
    if (temp_a0_2 != NULL) {
        Layout_clear(temp_a0_2);
        temp_s0_3 = M2C_FIELD(arg0, void **, 0x1BC);
        if (temp_s0_3 != NULL) {
            Layout_clear(temp_s0_3);
            operator_delete(temp_s0_3);
        }
    }
    temp_a0_3 = M2C_FIELD(arg0, void **, 0x1C0);
    if (temp_a0_3 != NULL) {
        Layout_clear(temp_a0_3);
        temp_s0_4 = M2C_FIELD(arg0, void **, 0x1C0);
        if (temp_s0_4 != NULL) {
            Layout_clear(temp_s0_4);
            operator_delete(temp_s0_4);
        }
    }
    temp_a0_4 = M2C_FIELD(arg0, void **, 0x1C4);
    if (temp_a0_4 != NULL) {
        Layout_clear(temp_a0_4);
        temp_s0_5 = M2C_FIELD(arg0, void **, 0x1C4);
        if (temp_s0_5 != NULL) {
            Layout_clear(temp_s0_5);
            operator_delete(temp_s0_5);
        }
    }
    temp_a0_5 = M2C_FIELD(arg0, void **, 0x1C8);
    if (temp_a0_5 != NULL) {
        Layout_clear(temp_a0_5);
        temp_s0_6 = M2C_FIELD(arg0, void **, 0x1C8);
        if (temp_s0_6 != NULL) {
            Layout_clear(temp_s0_6);
            operator_delete(temp_s0_6);
        }
    }
    temp_a0_6 = M2C_FIELD(arg0, s32 *, 0x1DC);
    if (temp_a0_6 != -1) {
        SoundStream_close(temp_a0_6);
    }
    D_00693D20 = 0;
    operator_delete(arg0);
}
