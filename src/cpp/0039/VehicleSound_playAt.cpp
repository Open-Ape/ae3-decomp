#include "common.h"
#include "placeholder.h"

extern "C" s32 sound_playAt(void *, s128, s32, s32, s32, s32, s32, f32);
extern "C" s32 SHandle_isAlive(s32);

/* Starts the stored sound at a place in the world, normally only if it is not playing yet; nothing calls it. */
extern "C" void VehicleSound_playAt(u8 *arg0, s128 arg1, f32 fparg0) {
    if ((FIELD(arg0, u8, 0x20) == 0) || !(SHandle_isAlive(FIELD(arg0, s32, 0x24)) & 0xFF)) {
        FIELD(arg0, s32, 0x24) = sound_playAt(arg0, arg1, 0x40, 0x40, 0, 0, 0, fparg0);
    }
}
