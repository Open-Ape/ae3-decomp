#include "common.h"
#include "m2c_macros.h"

void DroppedGadgets_destruct(s32 arg0) {
    s32 i;
    s32 j;
    void ***p;
    void **o;

    for (i = 2; i != 0; i = j) {
        j = i - 1;
        p = (void ***)((j * 4) + arg0);
        o = *p;
        if (o != NULL) {
            M2C_FIELD(*o, void (**)(void **), 4)(o);
            *p = NULL;
        }
    }
}
