#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00428B80();                   /* extern */
extern M2C_UNK D_006AF2E0;
extern s8 D_0073F240;
typedef struct { void *vt; s32 pad; s64 x; } S73F248;
extern S73F248 D_0073F248;
extern M2C_UNK func_0024CF1C;

void *func_0024CEC4(void) {
    if (D_0073F240 != 0) {
        goto block_2;
    }
    D_0073F248.vt = &D_006AF2E0;
    D_0073F248.x = 0;
    D_0073F240 = 1;
    func_00428B80(&func_0024CF1C);
block_2:
    return &D_0073F248;
}
