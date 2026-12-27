#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Layout_clear(void *);
M2C_UNK operator_delete(void *);

/* Frees the layout when the time of the shown name is over. */
void mgsItemName_delete(void *arg0) {
    void *temp_s0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x30);
    if (temp_t7 != NULL) {
        Layout_clear(temp_t7);
        temp_s0 = M2C_FIELD(arg0, void **, 0x30);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    operator_delete(arg0);
}
