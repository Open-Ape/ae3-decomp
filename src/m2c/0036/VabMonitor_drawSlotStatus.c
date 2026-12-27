#include "common.h"
s32 *debugText_get(void);
void DebugText_setColor();
void DebugText_moveTo();
void DebugText_setDepth();
void DebugText_print();
unsigned long gs_packRgbaq(s32, s32, s32, s32, f32);
void Sg2Slot_printEmptyLine(s32, s8 *);
void Sg2Slot_printCore(s32, s8 *);
void Sg2Slot_printEnvelopes(s8 *);
extern s32 D_007152B0;
extern s32 D_007152D8;
extern s32 D_007152E8;
extern s32 D_007152F8;
extern s32 D_00715300;
extern s32 D_00715308;
extern s32 D_00715348;

/* Writes the state and the loudness of all 48 voices of the sound chip on the screen. */
void VabMonitor_drawSlotStatus(void)
{
    s8 channel0[32], channel1[32], voice0[32], voice1[32], status[256];
    s64 rgba;

    Sg2Slot_printEmptyLine(0, channel0);
    Sg2Slot_printEmptyLine(1, channel1);
    Sg2Slot_printCore(0, voice0);
    Sg2Slot_printCore(1, voice1);
    Sg2Slot_printEnvelopes(status);
    DebugText_setDepth(debugText_get(), -0xE);
    rgba = gs_packRgbaq(0xFF, 0xFF, 0xFF, 0x80, 1.0f) << 0x20;
    DebugText_setColor(debugText_get(), rgba >> 0x20);
    DebugText_moveTo(debugText_get(), 0x1E, 0x64);
    DebugText_print(debugText_get(), &D_007152B0);
    DebugText_print(debugText_get(), &D_007152D8, channel0);
    DebugText_print(debugText_get(), &D_007152E8, channel1);
    DebugText_print(debugText_get(), &D_007152F8, voice0);
    DebugText_print(debugText_get(), &D_00715300, voice1);
    DebugText_print(debugText_get(), &D_00715308);
    DebugText_print(debugText_get(), &D_00715348, status);
}
