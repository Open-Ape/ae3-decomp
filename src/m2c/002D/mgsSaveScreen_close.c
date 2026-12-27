#include "common.h"
#include "m2c_macros.h"

M2C_UNK PackDirectory_destruct(void **);
M2C_UNK mgsSaveScreen_freeCardLayouts(void *);
M2C_UNK operator_delete(void **);
extern void *D_00693CCC;

/* Puts the save screen to rest after it has faded out and frees its pictures and its data directory. */
void mgsSaveScreen_close(void) {
    void **temp_s0;
    void *temp_s1;

    temp_s1 = D_00693CCC;
    M2C_FIELD(temp_s1, s16 *, 0x564) = -1;
    mgsSaveScreen_freeCardLayouts(temp_s1);
    temp_s0 = M2C_FIELD(temp_s1, void ***, 0x540);
    if (temp_s0 != NULL) {
        PackDirectory_destruct(temp_s0);
        operator_delete(temp_s0);
        M2C_FIELD(temp_s1, void ***, 0x540) = NULL;
    }
}
