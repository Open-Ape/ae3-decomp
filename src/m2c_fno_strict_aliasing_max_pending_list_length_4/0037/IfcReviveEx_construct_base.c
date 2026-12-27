/* matching device: -Os -G0 -fno-strict-aliasing --param max-pending-list-length=4 preserves the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);

/* Copy of the constructor for derived classes; makes the empty list of points and keeps the owning object; nobody
 * calls it. */
void IfcReviveEx_construct_base(void **arg0, s32 arg1) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_v0;

    temp_v0 = _Znwj(0x40);
    /* matching device: preserve the ordering of adjacent operations. */
    __asm__("" : "+r"(arg1) : : "memory");
    M2C_FIELD(temp_v0, s32 *, 0x10) = arg1;
    *arg0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 0) = 0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    M2C_FIELD(temp_v0, _Bool *, 0xC) = 0;
    /* matching device: spill the zero quadword and reload it for the final field. */
    M2C_FIELD(sp, volatile s128 *, 0x20) = 0;
    M2C_FIELD(temp_v0, s128 *, 0x20) = 0;
    M2C_FIELD(temp_v0, volatile s128 *, 0x30) = M2C_FIELD(sp, volatile s128 *, 0x20);
}
