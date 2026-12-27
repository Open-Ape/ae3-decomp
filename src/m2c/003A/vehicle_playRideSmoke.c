#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
M2C_UNK effects_playAt(void *, void *, s128);
extern M2C_UNK D_00720028;

/* Shows a puff of smoke at the given place when the player gets into or out of a vehicle. */
void vehicle_playRideSmoke(s32 arg0, s128 arg1) {
    u8 workspace[0x30] __attribute__((aligned(16)));

    Octaword_fromText(workspace + 0x10, &D_00720028);
    effects_playAt(workspace, workspace + 0x10, arg1);
}
