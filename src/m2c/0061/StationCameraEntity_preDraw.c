#include "common.h"
#include "m2c_macros.h"

void EntityStateMachine_preDraw(void *);
M2C_UNK func_006128E4(void *);

void StationCameraEntity_preDraw(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x330) = (s32) (M2C_FIELD(arg0, s32 *, 0x330) + 1);
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg0, s128 *, 0x270);
    EntityStateMachine_preDraw(M2C_FIELD(arg0, void **, 0x2E0));
    func_006128E4(arg0);
}
