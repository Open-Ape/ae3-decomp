#include "common.h"
#include "m2c_macros.h"

void func_0038C16C(void *);
M2C_UNK func_0038C18C(s32);
void func_0038C444(void *, int);
void func_0038C618(void *, f32, f32);
M2C_UNK _ZdlPv(s32);                                /* extern */
void *_Znwj(M2C_UNK);                               /* extern */
#ifdef VERSION_SCPS_15096
M2C_UNK func_0038C1A0(void *, M2C_UNK); /* extern */
#else
M2C_UNK func_0038C1A0(void *, M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
#endif
M2C_UNK func_0038C44C(s32, f32, f32, f32);          /* extern */
extern M2C_UNK D_006F6440;
extern M2C_UNK D_006F6448;

void func_002A8298(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    void *temp_t7;
    void *temp_v0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x208);
    if (temp_s0 != 0) {
        func_0038C18C(temp_s0);
        _ZdlPv(temp_s0);
    }
    M2C_FIELD(arg0, s32 *, 0x1F4) = arg1;
    temp_v0 = _Znwj(0x60);
    func_0038C16C(temp_v0);
    M2C_FIELD(arg0, s32 *, 0x208) = (s32) temp_v0;
#ifdef VERSION_SCPS_15096
    func_0038C1A0(temp_v0, 1);
#else
    func_0038C1A0(temp_v0, 1, &D_006F6440, &D_006F6448);
#endif
    M2C_FIELD(arg0, s32 *, 0x1F0) = arg2;
    M2C_FIELD(arg0, s32 *, 0x204) = 0;
    func_0038C444((void *) M2C_FIELD(arg0, s32 *, 0x208), 1);
    func_0038C618((void *) M2C_FIELD(arg0, s32 *, 0x208), 1.0f, 0.2f);
    temp_t7 = (void *)((M2C_FIELD(arg0, u32 *, 0x1F0) * 8) + (u32)arg0);
    func_0038C44C(M2C_FIELD(arg0, s32 *, 0x208), M2C_FIELD(temp_t7, f32 *, 0x60), M2C_FIELD(temp_t7, f32 *, 0x64), 0.5f);
}
