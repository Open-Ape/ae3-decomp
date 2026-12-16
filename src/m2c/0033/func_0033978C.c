#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"
void *_Znwj(u32);
void func_00339578();
s32 func_003439A0();
extern s32 D_0069721C;
extern M2C_UNK D_006B3148;
extern const s128 D_0070F510;
extern const s128 D_0070F520;
extern const s128 D_0070F530;
typedef struct { void * a; void * b; } StateCopy;
extern const StateCopy D_0070F540;

void *func_0033978C(void *arg0) {
    s128 temp_t6;
    s32 temp_s0;
    void *temp_v0;
    void *var_t4;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    temp_t6 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s128 *, 0x10);
    if (EQ128(temp_t6, (s128) D_0070F510) == 0) {
        if (EQ128(temp_t6, (s128) D_0070F520) == 0) {
            if (func_003439A0(temp_s0, 5) != 0) {
                if (func_003439A0(temp_s0, 0x16) != 0) {
                    temp_v0 = _Znwj(0x40);
                    M2C_FIELD(temp_v0, s32 *, 0x20) = temp_s0;
                    M2C_FIELD(temp_v0, s32 *, 0x24) = 0;
                    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) D_0070F530;
                    var_t4 = temp_v0;
                    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B3148;
                    M2C_FIELD(temp_v0, _Bool *, 0x28) = 0;
                    M2C_FIELD(temp_v0, _Bool *, 0x29) = 0;
                    M2C_FIELD(temp_v0, _Bool *, 0x2A) = 0;
                    M2C_FIELD(temp_v0, StateCopy *, 0x2C) = D_0070F540;
                } else {
                    goto block_7;
                }
            } else {
                goto block_7;
            }
        } else {
            goto block_7;
        }
    } else {
block_7:
        if (func_003439A0(temp_s0, 0x17) != 0) {
            func_00339578(D_0069721C);
        }
        var_t4 = NULL;
    }
    return var_t4;
}
