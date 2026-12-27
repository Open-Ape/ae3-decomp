#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Layout_clear(void *);
M2C_UNK operator_delete(void *);
extern s32 D_00693A20;

/* Frees the picture shown for a short time, and forgets it if it was the current speech of an enemy. */
void MGSDispUI_delete(void *arg0) {
    void *temp_s0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x28);
    if (temp_t7 != NULL) {
        Layout_clear(temp_t7);
        temp_s0 = M2C_FIELD(arg0, void **, 0x28);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    D_00693A20 = ((D_00693A20 ^ (s32) arg0) == 0) ? 0 : D_00693A20;
    operator_delete(arg0);
}
