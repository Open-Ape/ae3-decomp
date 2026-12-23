#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"
M2C_UNK func_00165578();
void *entities_find_0020B130();
void Octaword_fromText(void *, const void *);
extern s128 D_0071DED0;
extern M2C_UNK D_0071DEE0;

void func_003896AC(void *arg0) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x50] __attribute__((aligned(16)));
    void (***temp_v0_2)(void *, s32);
    void *temp_s1;
    s32 var_t5;
    void **temp_v0;
    void **temp_v0_3;

    temp_s1 = arg0 + 0x30;
    temp_v0 = entities_find_0020B130(temp_s1);
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, void (***(**)(void **, s128))(void *, s32), 8)(temp_v0, D_0071DED0);
        if (temp_v0_2 != NULL) {
            (**temp_v0_2)(temp_v0_2, 1);
        }
    }
    Octaword_fromText(sp, &D_0071DEE0);
    var_t5 = 0;
    if (EQ128((s128) M2C_FIELD(arg0, s128 *, 0), M2C_FIELD(sp, s128 *, 0x0)) != 0) {
        var_t5 = EQ128((s128) M2C_FIELD(arg0, s128 *, 0x10), M2C_FIELD(sp, s128 *, 0x10)) != 0;
    }
    if (var_t5 & 0xFF) {
        temp_v0_3 = entities_find_0020B130(temp_s1);
        if (temp_v0_3 != NULL) {
            Octaword_fromText((sp + 0x30), arg0 + 0x50);
            func_00165578((sp + 0x20), (sp + 0x30), M2C_FIELD(temp_v0_3, s128 *, 0x30));
        }
    }
}
