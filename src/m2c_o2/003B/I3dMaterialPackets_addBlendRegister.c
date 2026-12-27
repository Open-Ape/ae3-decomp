#include "common.h"
#include "m2c_macros.h"

/* Appends the formula for mixing a texture layer with the picture behind it, unless the mode is 0; returns the new end. */
void *I3dMaterialPackets_addBlendRegister(void *arg0, void *arg1) {
    s64 var_t4;
    u32 temp_t6;
    void *var_v0;

    temp_t6 = M2C_FIELD(arg1, u32 *, 0x24);
    var_t4 = 0;
    var_v0 = arg0;
    if (temp_t6 != 0) {
        switch (temp_t6) {
        case 1:
            var_t4 = 0x40;
            break;
        case 2:
            var_t4 = 0;
            break;
        case 16:
            var_t4 = 0x44;
            break;
        case 17:
            var_t4 = 0x48;
            break;
        case 18:
            var_t4 = 0x42;
            break;
        case 32:
            var_t4 = 0x54;
            break;
        case 33:
            var_t4 = 0x58;
            break;
        case 34:
            var_t4 = 0x52;
            break;
        case 35: /* Last index in the retail jump table. */
            break;
        }
        M2C_FIELD(arg0, s64 *, 0) = var_t4;
        M2C_FIELD(arg0, s64 *, 8) = 0x42;
        var_v0 = arg0 + 0x10;
    }
    return var_v0;
}
