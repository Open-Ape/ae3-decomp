#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036CDE0();           /* extern */
M2C_UNK func_0042B21C();           /* extern */
void func_0050FEE4(s32, s32, s32);           /* extern */
void func_0050FF54(s32, s32, s32);           /* extern */
void func_0050FFFC(s32, s32, s32);           /* extern */
void func_0051009C(s32, s32, s32);           /* extern */
void func_0051010C(s32, s32, s32);           /* extern */
void func_0051017C(s32, s32, s32);           /* extern */
void func_005101E4(s32, s32, s32);           /* extern */
extern M2C_UNK D_006EC628;

void func_00263B08(void *arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    {s32 e = M2C_FIELD(arg0, s32 *, 0x24); func_0050FEE4(M2C_FIELD(arg0, s32 *, 0x20), e, 0);}
    {s32 e = M2C_FIELD(arg0, s32 *, 0x44); func_0050FF54(M2C_FIELD(arg0, s32 *, 0x40), e, 0);}
    {s32 e = M2C_FIELD(arg0, s32 *, 0x6C); func_0050FFFC(M2C_FIELD(arg0, s32 *, 0x68), e, 0);}
    {s32 e = M2C_FIELD(arg0, s32 *, 0x78); func_0051009C(M2C_FIELD(arg0, s32 *, 0x74), e, 0);}
    {s32 e = M2C_FIELD(arg0, s32 *, 0x84); func_0051010C(M2C_FIELD(arg0, s32 *, 0x80), e, 0);}
    {s32 e = M2C_FIELD(arg0, s32 *, 0x90); func_0051017C(M2C_FIELD(arg0, s32 *, 0x8C), e, 0);}
    {s32 e = M2C_FIELD(arg0, s32 *, 0x9C); func_005101E4(M2C_FIELD(arg0, s32 *, 0x98), e, 0);}
    temp_s1 = M2C_FIELD(arg0, s32 *, 0x20);
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x24);
    func_0042B21C(temp_s1, temp_s0, 0);
    temp_s2 = M2C_FIELD(arg0, s32 *, 0x40);
    temp_s1_2 = M2C_FIELD(arg0, s32 *, 0x44);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - (((s32) (temp_s0 - temp_s1) >> 2) * 4));
    func_0042B21C(temp_s2, temp_s1_2, 0);
    temp_s2_2 = M2C_FIELD(arg0, s32 *, 0x68);
    temp_s0_2 = M2C_FIELD(arg0, s32 *, 0x6C);
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x44) - (((s32) (temp_s1_2 - temp_s2) >> 2) * 4));
    func_0042B21C(temp_s2_2, temp_s0_2, 0);
    temp_s2_3 = M2C_FIELD(arg0, s32 *, 0x74);
    temp_s1_3 = M2C_FIELD(arg0, s32 *, 0x78);
    M2C_FIELD(arg0, s32 *, 0x6C) = (s32) (M2C_FIELD(arg0, s32 *, 0x6C) - (((s32) (temp_s0_2 - temp_s2_2) >> 2) * 4));
    func_0042B21C(temp_s2_3, temp_s1_3, 0);
    temp_s2_4 = M2C_FIELD(arg0, s32 *, 0x80);
    temp_s0_3 = M2C_FIELD(arg0, s32 *, 0x84);
    M2C_FIELD(arg0, s32 *, 0x78) = (s32) (M2C_FIELD(arg0, s32 *, 0x78) - (((s32) (temp_s1_3 - temp_s2_3) >> 2) * 4));
    func_0042B21C(temp_s2_4, temp_s0_3, 0);
    temp_s2_5 = M2C_FIELD(arg0, s32 *, 0x8C);
    temp_s1_4 = M2C_FIELD(arg0, s32 *, 0x90);
    M2C_FIELD(arg0, s32 *, 0x84) = (s32) (M2C_FIELD(arg0, s32 *, 0x84) - (((s32) (temp_s0_3 - temp_s2_4) >> 2) * 4));
    func_0042B21C(temp_s2_5, temp_s1_4, 0);
    temp_s2_6 = M2C_FIELD(arg0, s32 *, 0x98);
    temp_s0_4 = M2C_FIELD(arg0, s32 *, 0x9C);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) - (((s32) (temp_s1_4 - temp_s2_5) >> 2) * 4));
    func_0042B21C(temp_s2_6, temp_s0_4, 0);
    M2C_FIELD(arg0, s32 *, 0x9C) = (s32) (M2C_FIELD(arg0, s32 *, 0x9C) - (((s32) (temp_s0_4 - temp_s2_6) >> 2) * 4));
    {
    void *p = (u8 *)arg0 + 0xA8;
    if (M2C_FIELD(arg0, u8 *, 0xAD) == 0) {
        func_0036CDE0(p, &D_006EC628);
        M2C_FIELD(arg0, u8 *, 0xAD) = 1U;
    }
    }
}
