#include "common.h"
#include "m2c_macros.h"

void **func_00352868(void *);
void func_00441F40();
extern s128 D_007128C0;
extern s128 D_007129F0;

void func_0034BCC0(void *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x40] __attribute__((aligned(16)));
    void **temp_v0;
    void **var_s0;
    void *var_s1;

    var_s1 = arg0;
    temp_v0 = func_00352868(arg0);
    if (temp_v0 != NULL) {
        var_s0 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_007128C0);
        func_00441F40(sp);
        M2C_FIELD(M2C_FIELD(var_s1, void **, 0), void (**)(void *, void *), 0x10)(var_s1, sp);
        M2C_FIELD(*var_s0, void (**)(void **, s128, void *), 0x10)(var_s0, D_007129F0, sp);
        M2C_FIELD(var_s1, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x30);
    }
}
