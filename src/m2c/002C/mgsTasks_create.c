#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);

/* Makes an empty task list for the displays of a scene of Mesal Gear Solid. */
void *mgsTasks_create(void) {
    M2C_UNK **p = operator_new(4);
    *p = NULL;
    return p;
}
