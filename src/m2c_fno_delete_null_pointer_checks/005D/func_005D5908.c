/* matching device: -Os -G0 -fno-delete-null-pointer-checks preserves instruction ordering and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void ***);
void ***_Znwj(M2C_UNK);
void func_0025F5DC();

s128 func_005D5908(void *arg0, f32 fparg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void ***temp_v0;
    void **temp_a0;
    void **temp_t7;

    temp_v0 = _Znwj(4);
    func_0025F5DC(temp_v0, M2C_FIELD(arg0, s32 *, 0x190));
    temp_a0 = *temp_v0;
    M2C_FIELD(*temp_a0, void (**)(void **, void *, M2C_UNK, f32), 0x1C)(temp_a0, (sp + 0x0), 0x111, fparg0);
    if (temp_v0 != NULL) {
        temp_t7 = *temp_v0;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        _ZdlPv(temp_v0);
    }
    /* matching device: hold returned quadword in v0. */
    register s128 result asm("v0") = M2C_FIELD(sp, s128 *, 0x0);

    /* matching device: retain the return-value copy in the upper stack slot. */
    M2C_FIELD(sp, volatile s128 *, 0x30) = result;
    return result;
}
