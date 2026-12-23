#include "common.h"
#include "m2c_macros.h"

void func_0020BD78(void *, M2C_UNK, f32);
void **getPlayer();
f32 func_00381D58(f32);

void WaitingForGetOut_onFirstUpdate(void *arg0) {
    func_0020BD78(M2C_FIELD(arg0, void **, 0x14) + 0x80, 0, func_00381D58(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0xF34)));
    M2C_FIELD(arg0, s128 *, 0x50) = (s128) M2C_FIELD(getPlayer(), s128 *, 0x30);
}
