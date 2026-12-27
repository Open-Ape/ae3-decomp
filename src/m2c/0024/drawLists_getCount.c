#include "common.h"
#include "m2c_macros.h"

void *operator_new(M2C_UNK);
M2C_UNK DrawListTable_construct(void *);
extern void *D_006AF340;

/* Number of lists for flat drawing, always 35; nothing calls it. */
s32 drawLists_getCount(void) {
    void *temp_v0;

    if (D_006AF340 == NULL) {
        temp_v0 = operator_new(0x464);
        DrawListTable_construct(temp_v0);
        D_006AF340 = temp_v0;
    }
    return 0x23;
}
