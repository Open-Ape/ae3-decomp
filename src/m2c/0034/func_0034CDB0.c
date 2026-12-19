#include "common.h"
#include "m2c_macros.h"
void func_003214CC(void **arg0);
void func_00323938(void *, u8);
void func_0033A980(void *arg0, s32 arg1);
void func_0034C0A8(void *arg0);
void func_0034CFC8(void *, u8);
void func_00351358(void *arg0);
void func_00352CA4(void *);
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B3A68;
extern M2C_UNK D_006B3AB8;
typedef f32 (*Callback)(f32);
f32 func_00331860(f32);

/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void _ZdlPv(void *);
void func_0034CDB0(void *arg0) {
    f32 temp_f3;
    f32 temp_f6;
    void *temp_s0;
    void *temp_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3A68;
    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    func_0034C0A8(M2C_FIELD(temp_s0, void **, 0x40C));
    /* matching device: name the first zero before the two clamped stores. */
    f32 zero = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x144) = zero;
    M2C_FIELD(temp_s0, f32 *, 0x160) = 0.0f;
    temp_f6 = EE_fminn(0.0f, 0.5f);
    temp_f3 = EE_fminn(0.0f, 0.3f);
    M2C_FIELD(temp_s0, Callback *, 0x14C) = func_00331860;
    M2C_FIELD(temp_s0, Callback *, 0x168) = func_00331860;
    M2C_FIELD(temp_s0, f32 *, 0x158) = M2C_FIELD(temp_s0, f32 *, 0x154);
    M2C_FIELD(temp_s0, f32 *, 0x144) = temp_f3;
    M2C_FIELD(temp_s0, Callback *, 0x184) = func_00331860;
    M2C_FIELD(temp_s0, f32 *, 0x174) = M2C_FIELD(temp_s0, f32 *, 0x170);
    M2C_FIELD(temp_s0, f32 *, 0x190) = M2C_FIELD(temp_s0, f32 *, 0x18C);
    M2C_FIELD(temp_s0, f32 *, 0x164) = 0.5f;
    M2C_FIELD(temp_s0, f32 *, 0x180) = 0.5f;
    M2C_FIELD(temp_s0, f32 *, 0x160) = temp_f6;
    M2C_FIELD(temp_s0, f32 *, 0x17C) = temp_f6;
    void *group = M2C_FIELD(temp_s0, void **, 4);
    M2C_FIELD(temp_s0, f32 *, 0x148) = 0.3f;
    M2C_FIELD(temp_s0, f32 *, 0x15C) = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x178) = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x194) = 0.0f;
    func_00323938(group, 1);
    void *parent = M2C_FIELD(temp_s0, void **, 0x2E4);
    void *receiver = M2C_FIELD(parent, void **, 4);
    M2C_FIELD(temp_s0, f32 *, 0x918) = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x83C) = 0.0f;
    M2C_FIELD(temp_s0, f32 *, 0x8C0) = 1.0f;
    func_0033A980(receiver, -1);
    temp_s1 = M2C_FIELD(temp_s0, void **, 0x40C);
    func_00352CA4(temp_s1);
    M2C_FIELD(temp_s1, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_s0, s8 *, 0x47C) = 0;
    if (M2C_FIELD(arg0, u8 *, 0x150) != 0) {
        func_0034CFC8(arg0, 1);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x184) = &D_006B3AB8;
    func_003214CC(arg0 + 0x184);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    _ZdlPv(arg0);
}
