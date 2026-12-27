#include "common.h"
#include "m2c_macros.h"

void *EntityHandle_assign(void *, void *);
void Matrix_construct(void *);
extern s128 D_0071F160;

/* Called for each entity: one that has the mark robo_target0 becomes the target of the robot. */
void RobotTargetFinder_visit(void *arg0, void **arg1) {
    u8 sp[64];
    Matrix_construct(sp);
    if (M2C_FIELD(*arg1, s32 (**)(void **, s128, void *), 0xC)(arg1, D_0071F160, sp) & 0xFF) {
        EntityHandle_assign(M2C_FIELD(arg0, void **, 4) + 0x9A0, arg1);
    }
}
