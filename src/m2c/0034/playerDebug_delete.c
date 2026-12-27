#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
M2C_UNK playerDebug_clearShapes();
M2C_UNK vector_destruct_PlayerDebugShape();
extern void *playerDebug;

void playerDebug_delete(void) {
    void *temp_s0;

    temp_s0 = playerDebug;
    if (temp_s0 != NULL) {
        playerDebug_clearShapes(temp_s0);
        vector_destruct_PlayerDebugShape(temp_s0 + 0xC);
        operator_delete(temp_s0);
    }
    playerDebug = NULL;
}
