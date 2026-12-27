#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_clear();
M2C_UNK operator_delete(void *);

/* Deletes the picture of a guide; called when the guide is removed. */
void guide_deleteSign(void *arg0) {
    if (arg0 != NULL) {
        Layout_clear(arg0);
        operator_delete(arg0);
    }
}
