#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();
M2C_UNK func_0016525C();
M2C_UNK func_0020B944();
M2C_UNK func_002801EC();
s32 func_00281870();
s32 func_00281994();
M2C_UNK func_003A6070();
M2C_UNK func_0041A3B0();
extern M2C_UNK VehicleEntity_tank_vtable;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &VehicleEntity_tank_vtable;
    temp_s0 = arg0 + 0xB50;
    func_002801EC(func_00281994(func_00281870()), M2C_FIELD(arg0, s32 *, 0xA30));
    func_0020B944(M2C_FIELD(arg0, s32 *, 0xA60));
    if (func_001651E4(temp_s0) == 0) {
        goto block_2;
    }
    func_0016525C(temp_s0, 3);
block_2:
    func_003A6070(arg0);
    if (release)
        func_0041A3B0(arg0);
    return;
}

void VehicleEntity_tank_destruct_base(void *arg0) {
    destroy(arg0, 0);
}

void VehicleEntity_tank_destruct(void *arg0) {
    destroy(arg0, 0);
}

void VehicleEntity_tank_delete(void *arg0) {
    destroy(arg0, 1);
}
