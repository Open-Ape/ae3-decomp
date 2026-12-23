#include "common.h"
#include "m2c_macros.h"

void TravelDemoManagerEntity_006B7198_preDraw(void *arg0) {
    s32 v = M2C_FIELD(arg0, s32 *, 0x58) + 1;
    M2C_FIELD(arg0, s32 *, 0x58) = v;
    func_00278014(M2C_FIELD(arg0, void **, 0x98));
    return;
}
