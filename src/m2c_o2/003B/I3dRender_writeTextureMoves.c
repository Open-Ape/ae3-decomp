#include "common.h"
#include "m2c_macros.h"

s32 gsImage_addUpload();
s32 gsImage_addMove();

/* Appends the uploads of new textures and the copies of those that moved, in the order of the video memory; returns
 * the new end of the packet. */
s32 I3dRender_writeTextureMoves(void *arg0, s32 arg1) {
    s32 temp_a2;
    s32 temp_s3;
    s32 temp_t6;
    s32 temp_t7;
    s32 var_s1;
    s32 var_v0;
    void *var_s0;

    var_v0 = arg1;
    temp_s3 = arg0 + 0x6868;
    var_s0 = M2C_FIELD(arg0, void **, 0x686C);
    var_s1 = M2C_FIELD(arg0, s32 *, 0x24);
    if (var_s0 != temp_s3) {
        do {
            temp_a2 = M2C_FIELD(var_s0, s32 *, 0x24);
            temp_t6 = M2C_FIELD(var_s0, s32 *, 0x20);
            M2C_FIELD(var_s0, s32 *, 0x24) = var_s1;
            if (!(temp_t6 & 1)) {
                if (temp_t6 & 0x10000) {
                    M2C_FIELD(var_s0, s32 *, 0x20) = (s32) (temp_t6 & 0xFFFEFFFF);
                    var_v0 = gsImage_addUpload(M2C_FIELD(var_s0, s32 *, 0x28), var_v0, var_s1 << 5);
                    M2C_FIELD(arg0, s32 *, 0x70C0) = (s32) (M2C_FIELD(arg0, s32 *, 0x70C0) + M2C_FIELD(var_s0, s32 *, 0x2C));
                } else if (var_s1 != temp_a2) {
                    var_v0 = gsImage_addMove(M2C_FIELD(var_s0, s32 *, 0x28), var_v0, temp_a2 << 5, var_s1 << 5);
                    M2C_FIELD(arg0, s32 *, 0x70C4) = (s32) (M2C_FIELD(arg0, s32 *, 0x70C4) + M2C_FIELD(var_s0, s32 *, 0x2C));
                }
            }
            temp_t7 = M2C_FIELD(var_s0, s32 *, 0x2C);
            var_s0 = M2C_FIELD(var_s0, void **, 4);
            var_s1 += temp_t7;
        } while (var_s0 != temp_s3);
    }
    return var_v0;
}
