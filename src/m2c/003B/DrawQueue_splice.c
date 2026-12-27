#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Moves all nodes of another drawing queue to the end of this one; joins the queues of drawing states whose textures
 * fit into video memory together. */
s32 DrawQueue_splice(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s32 *, 0x24) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), s32 *, 4) = M2C_FIELD(arg1, s32 *, 4);
        M2C_FIELD(arg0, void **, 0xC) = M2C_FIELD(arg1, void **, 0xC);
        M2C_FIELD(arg1, void **, 4) = NULL;
        M2C_FIELD(arg0, s32 *, 0x24) += M2C_FIELD(arg1, s32 *, 0x24);
        M2C_FIELD(arg1, void **, 0xC) = arg1;
        M2C_FIELD(arg1, s32 *, 0x24) = 0;
    }
    return 0;
}
