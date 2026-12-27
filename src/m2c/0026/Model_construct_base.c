#include "common.h"
#include "m2c_macros.h"

M2C_UNK Model_reset(s32);
M2C_UNK Matrix_construct(s32);
M2C_UNK BoundingBox_construct(s32);

void Model_construct_base(s32 arg0) {
    Matrix_construct(arg0 + 0x50);
    BoundingBox_construct(arg0 + 0xD0);
    Model_reset(arg0);
}
