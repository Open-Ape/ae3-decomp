#include "common.h"
#include "m2c_macros.h"
s32 *debugText_get(void);
void DebugText_setColor();
void DebugText_moveTo();
void DebugText_setDepth();
void DebugText_print();
unsigned long gs_packRgbaq(s32, s32, s32, s32, f32);
extern s32 D_00715268;
extern s32 D_00715278;
extern s32 D_00715288;
extern s32 D_00715298;
extern s32 D_007152A0;

/* Writes the chosen numbers of the bank and the effect on the screen; the one that can be changed blinks. */
void VabMonitor_drawSelection(void *arg0)
{
    s32 temp_t6;
    s32 var_s2;
    s32 var_t5;
    s64 temp_s0;

    var_s2 = 1;
    DebugText_setDepth(debugText_get(), -0xE);
    temp_s0 = gs_packRgbaq(0xFF, 0xFF, 0xFF, 0x80, 1.0f) << 0x20;
    DebugText_setColor(debugText_get(), temp_s0 >> 0x20);
    DebugText_moveTo(debugText_get(), 0x1E, 0x1E);
    DebugText_print(debugText_get(), &D_00715268);
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x24);
    var_t5 = 1;
    if (temp_t6 == 0) {
        var_t5 = (((s32)M2C_FIELD(arg0, s32 *, 0x14) >> 2) & 7) != 0;
    }
    if (temp_t6 == 1) {
        var_s2 = (((s32)M2C_FIELD(arg0, s32 *, 0x14) >> 2) & 7) != 0;
    }
    if (var_t5 != 0) {
        DebugText_print(debugText_get(), &D_00715278, M2C_FIELD(arg0, s32 *, 0x18));
    } else {
        DebugText_print(debugText_get(), &D_007152A0);
    }
    if (var_s2 != 0) {
        DebugText_print(debugText_get(), &D_00715288, M2C_FIELD(arg0, s32 *, 0x1C));
    } else {
        DebugText_print(debugText_get(), &D_00715298);
    }
    DebugText_moveTo(debugText_get(), 0x1E, 0x3C);
}
