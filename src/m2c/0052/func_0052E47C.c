#include "common.h"
#include "m2c_macros.h"
void func_002565D8();
s32 func_00256640();
void func_002A7B54();
s32 func_002B5248();
s32 func_0031A888();
s32 func_0038C638();
void func_0052E310(u8 *);
void func_00530BF4();
s32 func_005310D8();
void func_0053141C(u8 *);
extern u32 D_00649DC4;
extern s8 D_0072C798;
extern s32 D_00771530;

void func_0052E47C(void *arg0)
{
    s32 temp_a0;

    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        func_0052E310(arg0);
        return;
    }
    func_0053141C(arg0);
    if (D_0072C798 == 0) {
        func_002565D8(&D_00771530);
        D_0072C798 = 1;
    }
    func_00256640(&D_00771530);
    func_002B5248(arg0 + 0x230);
    func_002B5248(arg0 + 0x290);
    func_002B5248(arg0 + 0x2F0);
    func_002B5248(arg0 + 0x350);
    func_002B5248(arg0 + 0x3B0);
    func_002B5248(arg0 + 0x410);
    func_002B5248(arg0 + 0x470);
    func_0038C638(arg0 + 0x4D0);
    if (M2C_FIELD(arg0, u8 *, 0xD0) != 0) {
        func_005310D8(arg0 + 0xD0, 0);
    }
    func_00530BF4(arg0 + 0xF0);
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x174);
    if (temp_a0 != 0) {
        func_002A7B54(temp_a0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
#ifdef VERSION_SCPS_15096
        func_0031A888(0x7000, 0x7200, 0x2000, 0x1C00, 0x40000000, -1, 12);
#else
        func_0031A888(0x7000, (0x800 - ((s32)(D_00649DC4 + ((u32)D_00649DC4 >> 0x1F)) >> 1)) * 0x10, 0x2000,
                      D_00649DC4 * 0x10, 0x40000000, -1, 12);
#endif
    }
}
