#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Slot_printCore();

/* Asks for the state of the sound chip's voices without using the answer; nothing calls it. */
void SoundTester_readSlotStatus(void) {
    u8 sp[0x40];
    Sg2Slot_printCore(0, sp);
    Sg2Slot_printCore(1, sp);
}
