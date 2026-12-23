#include "m2c_ee_packed.h"
#include "m2c_macros.h"
void *_Znwj(M2C_UNK);
void func_00104470();
void func_00105618();
void func_00105634();
void func_00106094(u128, u8);
void func_001085EC();
void func_00108990(void *, f32);
void func_00108A08(f32);
void func_0010A3DC();
void func_0010BCD0();
void func_0010CD14();
void func_0010DF0C();
void func_0020AD90();
void Entity_kill();
void entities_killKinds(s32);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
void func_00442374();
extern M2C_UNK D_006B9748;

void func_0044BBC0(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s128 pair;
    s32 mode;

    mode = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78)) == 0) {
        if (!((M2C_FIELD(arg0, f32 *, 0x6C)) > 0.0f)) {
            mode = M2C_FIELD(arg0, s32 *, 0x60);
        }
    }
    switch (mode) {
    case 0:
        func_00104470(arg0, 1);
        func_0026CCF0(0.5f);
        func_00105618();
        func_0010CD14(arg0 + 0x8C0);
        break;

    case 3:
        func_0010A3DC(arg0 + 0xB00);
#ifdef VERSION_SCPS_15096
        func_00442374(_Znwj(0x2170));
#else
        func_00442374(_Znwj(0x21A0));
#endif
        func_0026CD6C(0.5f);
        func_0010DF0C(arg0 + 0x94);
        Entity_kill(arg0);
        func_00108A08(0.0f);
        func_001085EC();
        func_0020AD90(sp, 7, 0, 0, 0);
        entities_killKinds(M2C_FIELD(sp, s32 *, 0x0));
        func_00105634();
        break;

    case 2: {
        s32 bits = 0;

        pair = m2c_ee_ppacw_bits(bits, bits);
        func_00106094(m2c_ee_ppacw(pair, pair), 1);
        f32 z;
        /* matching device: reuse the integer zero from both packed pairs as a float. */
        __asm__("" : "=r"(z) : "0"(bits));
        func_00108990(&D_006B9748, z);
    }
        func_00104470(arg0, 1);
        break;

    case 1:
        func_0010BCD0();
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 0.5f;
        break;
    }
}
