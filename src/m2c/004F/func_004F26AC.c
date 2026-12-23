#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
void func_0026CF50(f32);
void func_0020AD90();
void entities_setRunningKinds();
int getPlayer(void);
s32 func_002B3630();
void func_002B391C();
extern s32 D_0069266C;
extern s128 D_006E8B40;

s32 func_004F26AC(void *arg0) {
    s32 buf[4];
    s32 temp_t6;
    s32 temp_t7;
    s32 temp_t7_2;
    s32 temp_v0;
    s32 var_v0;
    void **temp_v0_2;
    void **temp_v0_3;

    temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    temp_t6 = temp_t7 - 1;
    if (temp_t7 > 0) {
        M2C_FIELD(arg0, s32 *, 4) = temp_t6;
        if (temp_t6 == 0) {
            func_0020AD90(buf, 1, 2, 5, 8);
            entities_setRunningKinds(buf[0]);
            func_0026CF50(0.3f);
            if (D_0069266C == 0) {
#ifdef VERSION_SCES_53642
                temp_v0 = (s32)_Znwj(0x34);
#else
                temp_v0 = (s32)_Znwj(0x30);
#endif
                func_002B3630(temp_v0);
                D_0069266C = temp_v0;
            }
            func_002B391C(D_0069266C);
        }
        goto block_5;
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 8) - 1;
    M2C_FIELD(arg0, s32 *, 8) = temp_t7_2;
    if (temp_t7_2 == 0) {
        entities_setRunningKinds(-1);
        temp_v0_2 = (void **)getPlayer();
        temp_v0_3 = M2C_FIELD(*temp_v0_2, void **(**)(void **, s128), 8)(temp_v0_2, D_006E8B40);
        M2C_FIELD(*temp_v0_3, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_3, 0, 0);
        var_v0 = 0;
    } else {
block_5:
        var_v0 = 1;
    }
    return var_v0;
}
