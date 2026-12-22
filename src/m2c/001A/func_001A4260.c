#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018B5E8(void *, M2C_UNK);
extern M2C_UNK D_006ABF20;
/* The guard byte of D_00734078. In the US and European versions it sits at the address $gp holds and has that name; in
   the Japanese version the two are apart. */
#ifdef VERSION_SCPS_15096
extern s8 D_JP_00710560;
#define GUARD D_JP_00710560
#else
extern s8 D_00734070;
#define GUARD D_00734070
#endif
extern M2C_UNK *D_00734078;

s32 func_001A4260(void *arg0) {
    if (GUARD == 0) {
        GUARD = 1;
        D_00734078 = &D_006ABF20;
    }
    M2C_FIELD(arg0, f32 *, 0x5F4) = 0.1f;
    M2C_FIELD(arg0, s32 *, 0x5F8) = 1;
    M2C_FIELD(arg0, f32 *, 0x5F0) = 0.1f;
    M2C_FIELD(arg0, M2C_UNK ***, 0x604) = &D_00734078;
    func_0018B5E8(arg0 + 0x608, 3);
    return 0;
}
