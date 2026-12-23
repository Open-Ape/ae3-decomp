#include "common.h"
#include "m2c_macros.h"
void func_0020AD90();
void entities_setRunningKinds();
int getPlayer();
extern s128 D_0071D9E0;
extern s128 D_0071DAB0;

void func_00618058(void *arg0) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x10] __attribute__((aligned(16)));
    void **temp_a0;
    void **temp_v0;
    void **temp_v0_2;
    void **temp_v0_3;
    void *var_s0;

    var_s0 = arg0;
    func_0020AD90(sp, 1, 5, 0, 0);
    entities_setRunningKinds(M2C_FIELD(sp, s32 *, 0x0));
    temp_v0 = (void **)getPlayer();
    temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_0071DAB0);
    M2C_FIELD(*temp_v0_2, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_2, 1, 0);
    temp_a0 = M2C_FIELD(var_s0, void ***, 4);
    temp_v0_3 = M2C_FIELD(*temp_a0, void **(**)(void **, s128), 8)(temp_a0, D_0071D9E0);
    if (temp_v0_3 != NULL) {
        M2C_FIELD(*temp_v0_3, void (**)(void **), 0xC)(temp_v0_3);
    }
}
