#include "common.h"
#include "m2c_macros.h"

#ifdef VERSION_SCPS_15096
M2C_UNK func_0038C1A0(void *, M2C_UNK);
#else
M2C_UNK func_0038C1A0(void *, M2C_UNK, void *, void *);
#endif
void func_0038C444(void *, int);
void func_0038C618(void *, f32, f32);
M2C_UNK func_00257520(void *);                      /* extern */
extern M2C_UNK D_006EB8E0;
extern M2C_UNK D_006EB8F0;

void func_00257B88(void *arg0, s32 arg1, s128 arg2, f32 fparg0) {
    void *temp_s0;

    temp_s0 = arg0 + 0x30;
#ifdef VERSION_SCPS_15096
    func_0038C1A0(temp_s0, arg1);
#else
    func_0038C1A0(temp_s0, arg1, &D_006EB8F0, &D_006EB8E0);
#endif
    func_0038C618(temp_s0, 1.0f, 0.0f);
    func_0038C444(temp_s0, 1);
    M2C_FIELD(arg0, f32 *, 0x90) = fparg0;
    M2C_FIELD(arg0, s128 *, 0xA0) = arg2;
    func_00257520(arg0);
}
