#include "common.h"
#include "name_compare.h"
#include "placeholder.h"

extern s128 D_0071FAB0;

extern "C" s32 VehicleEntity_tank_getMatrix(u8 *arg0, s128 arg1, u8 *arg2) {
    u8 *temp_14;

    if (sameName(arg1, D_0071FAB0)) {
        temp_14 = FIELD(arg0, u8 *, 0xA30);
        FIELD(arg2, s128, 0) = (s128) FIELD(temp_14, s128, 0x50);
        FIELD(arg2, s128, 0x10) = (s128) FIELD(temp_14, s128, 0x60);
        FIELD(arg2, s128, 0x20) = (s128) FIELD(temp_14, s128, 0x70);
        FIELD(arg2, s128, 0x30) = (s128) FIELD(temp_14, s128, 0x80);
        return 1;
    }
    return 0;
}
