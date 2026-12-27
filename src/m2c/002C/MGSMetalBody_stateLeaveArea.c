#include "common.h"
#include "m2c_macros.h"

M2C_UNK stageCommand_changeArea(void *, void *);
M2C_UNK MGSMetalBody_cameraBehindPlayer(void *);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_006FAF00;
extern M2C_UNK D_006FAF08;

/* Waits until the beaten robot has come to rest and then sends the player to the next area. */
void MGSMetalBody_stateLeaveArea(void *arg0) {
    u8 workspace[0x40] __attribute__((aligned(16)));

    MGSMetalBody_cameraBehindPlayer(arg0);
    if (!(M2C_FIELD(arg0, s32 *, 0x290) & 0xF)) {
        M2C_FIELD(arg0, s32 *, 0x280) = (s32) (M2C_FIELD(arg0, s32 *, 0x280) | 0x80000000);
        Octaword_fromText(workspace + 0x20, &D_006FAF00);
        Octaword_fromText(workspace, &D_006FAF08);
        stageCommand_changeArea(workspace + 0x20, workspace);
    }
}
