#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSGeneratorAreas_addCollision(s32, s32);

void MGSGeneratorEntity_preDraw(s32 arg0) {
    MGSGeneratorAreas_addCollision(arg0 + 0x60, arg0);
}
