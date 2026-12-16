#include "common.h"
#include "m2c_macros.h"
void func_0010CD14();
void func_0010CD64(void *, f32);
void func_0010CEF4();
void func_0010D13C(void *, void *, const void *, s32, s32);
void func_0010D1AC();
void func_0010D6D4(void *, void *, const void *, s32);
extern M2C_UNK D_006BF7D0;
extern M2C_UNK D_006C0DE0;
extern M2C_UNK D_006C0DF8;
extern M2C_UNK D_006C0E08;
extern M2C_UNK D_006C0E18;
extern M2C_UNK D_006C0E28;
extern M2C_UNK D_006C0E38;
extern M2C_UNK D_006C0E50;
extern M2C_UNK D_006C0E68;
extern M2C_UNK D_006C0E80;

void func_0047EBD0(void *arg0) {
    s32 var_s1;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s1;
    void *temp_s2;
    void *temp_s3;

    temp_s0 = arg0 + 0x1D0;
    var_s1 = 0;
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(var_s1));
    func_0010D13C(temp_s0, arg0, &D_006BF7D0, 0, 128);
    func_0010CD14(temp_s0);
    func_0010CEF4(temp_s0, 1);
    do {
        temp_s0_2 = arg0 + (var_s1 * 0xE0);
        var_s1 += 1;
        temp_s0_3 = temp_s0_2 + 0x2B0;
        func_0010D13C(temp_s0_3, arg0, &D_006C0DE0, 8, 8);
        func_0010CD14(temp_s0_3);
    } while (var_s1 < 4);
    temp_s1 = arg0 + 0x630;
    func_0010D1AC(arg0 + 0x2B0, &D_006C0DF8);
    temp_s3 = arg0 + 0x6B0;
    temp_s0_4 = arg0 + 0x730;
    func_0010D1AC(arg0 + 0x390, &D_006C0E08);
    temp_s2 = arg0 + 0x7B0;
    func_0010D1AC(arg0 + 0x470, &D_006C0E18);
    func_0010D1AC(arg0 + 0x550, &D_006C0E28);
    func_0010D6D4(temp_s1, arg0, &D_006C0E38, 0);
    func_0010D6D4(temp_s3, arg0, &D_006C0E50, 0);
    func_0010D6D4(temp_s0_4, arg0, &D_006C0E68, 0);
    func_0010D6D4(temp_s2, arg0, &D_006C0E80, 0);
    func_0010CD64(temp_s1, 0.0f);
    func_0010CD64(temp_s3, 1.0f);
    func_0010CD64(temp_s0_4, 4.0f);
    func_0010CD64(temp_s2, 7.0f);
    M2C_FIELD(arg0, s8 *, 0x6A9) = 0;
    M2C_FIELD(arg0, s8 *, 0x729) = 0;
    M2C_FIELD(arg0, s8 *, 0x7A9) = 0;
    M2C_FIELD(arg0, s8 *, 0x829) = 0;
}
