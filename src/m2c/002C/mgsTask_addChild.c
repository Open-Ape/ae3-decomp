#include "common.h"
#include "m2c_macros.h"

/* Ties a task to another one, so that both end together; nothing in the program calls it. */
void mgsTask_addChild(void *arg0, void *arg1) {
    M2C_FIELD(arg1, void **, 8) = (void *) M2C_FIELD(arg0, void **, 8);
    M2C_FIELD(arg0, void **, 8) = arg1;
}
