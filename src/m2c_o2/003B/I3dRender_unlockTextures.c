#include "common.h"
#include "m2c_macros.h"

M2C_UNK VramBlock_unlink(void *, M2C_UNK);

/* Allows all textures of the pass that ends here to be replaced by later ones; called when their uploads are written. */
void I3dRender_unlockTextures(void *arg0) {
    s32 temp_s0;
    void *var_t6;

    temp_s0 = arg0 + 0x6868;
    var_t6 = M2C_FIELD(arg0, void **, 0x687C);
    if (var_t6 != temp_s0) {
        do {
            M2C_FIELD(var_t6, s32 *, 0x20) = (s32) ((M2C_FIELD(var_t6, s32 *, 0x20) & ~0x111) | 0x10);
            VramBlock_unlink(var_t6, 2);
            var_t6 = M2C_FIELD(arg0, void **, 0x687C);
        } while (var_t6 != temp_s0);
    }
    M2C_FIELD(arg0, s32 *, 0x709C) = (s32) M2C_FIELD(arg0, s32 *, 0x28);
}
