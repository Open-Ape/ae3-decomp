#include "common.h"

extern u8 D_006981F8;
extern char D_00715370[], D_007152F8[], D_00715300[];
void Sg2Slot_printCore(s32, char *);
void *debugText_get(void);
void DebugText_setDepth(void *, s32);
u64 gs_packRgbaq(s32, s32, s32, s32, f32);
void DebugText_setColor(void *, s32);
void DebugText_moveTo(void *, s32, s32);
void DebugText_print(void *, ...);

/* Writes the state of all 48 voices of the sound chip on the screen while a debug switch is on; nothing turns it on. */
void SoundTester_drawSlotStatus(void)
{
    if (D_006981F8) {
        char a[512], b[512];
        s32 color;

        Sg2Slot_printCore(0, a);
        Sg2Slot_printCore(1, b);
        DebugText_setDepth(debugText_get(), -14);
        color = gs_packRgbaq(255, 255, 255, 128, 1.0f);
        DebugText_setColor(debugText_get(), color);
        DebugText_moveTo(debugText_get(), 30, 100);
        DebugText_print(debugText_get(), D_00715370);
        DebugText_print(debugText_get(), D_007152F8, a);
        DebugText_print(debugText_get(), D_00715300, b);
    }
}
