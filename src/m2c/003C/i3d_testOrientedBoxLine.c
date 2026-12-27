#include "common.h"
#include "m2c_macros.h"

void vu0_crossProduct(void *, void *, void *);
M2C_UNK vu0_subtractVectors(void *, s32, s32);
s32 i3d_testBoxCrossAxes(void *, void *, s32, s32);
M2C_UNK i3d_rotateIntoFrame(void *, s32, void *);

/* Tells whether an endless line goes through a turned box, given by half sizes and matrix. */
s32 i3d_testOrientedBoxLine(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    u8 workspace[0x20] __attribute__((aligned(16)));

    vu0_subtractVectors(workspace, arg0, arg3 + 0x30);
    vu0_crossProduct(workspace, arg1, workspace);
    i3d_rotateIntoFrame(workspace + 0x10, arg3, arg1);
    return i3d_testBoxCrossAxes(workspace, workspace + 0x10, arg2, arg3);
}
