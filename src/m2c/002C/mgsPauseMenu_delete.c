#include "common.h"
#include "m2c_macros.h"

M2C_UNK screenModels_delete(s32);
M2C_UNK screenModels_resetLight();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Layout_clear(void *);
M2C_UNK operator_delete(void *);

/* Frees the pause menu of Mesal Gear Solid with its pictures and the hero's figure. */
void mgsPauseMenu_delete(void *arg0) {
    s32 temp_t7_3;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_t7;
    void *temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, void **, 0x184);
    if (temp_t7 != NULL) {
        Layout_clear(temp_t7);
        temp_s0 = M2C_FIELD(arg0, void **, 0x184);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    temp_t7_2 = M2C_FIELD(arg0, void **, 0x188);
    if (temp_t7_2 != NULL) {
        Layout_clear(temp_t7_2);
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x188);
        if (temp_s0_2 != NULL) {
            Layout_clear(temp_s0_2);
            operator_delete(temp_s0_2);
        }
    }
    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x180);
    if (temp_t7_3 != 0) {
        screenModels_delete(temp_t7_3);
    }
    screenModels_resetLight();
    operator_delete(arg0);
}
