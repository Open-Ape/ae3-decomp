#include "common.h"
#include "m2c_macros.h"
s32 func_00284178(void);
void func_003AFC08();
u64 *func_003AFE58(u64 *, u64, u64);
u64 *func_003B0A48(u64 *, u64, u64, u64);
u64 func_003B11D0(int, int, int, int, f32);
u64 func_003B1248(s32, s32, s32);
s32 func_003B76D0();
u32 func_003B7740(void *, f32);
void func_003B7798();
void * func_003B7A00();
extern void *D_00649434;
extern s32 D_00649DC4;

void func_00168BAC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 temp_s0;
    s32 temp_s1;
    void *temp_s2;
    u64 temp_s3;
    void *temp_s4;

    if (func_00284178() == 0) {
        temp_s2 = M2C_FIELD(D_00649434, void **, 0x2C);
        func_003AFC08(sp);
        func_003B76D0(temp_s2, func_003B7A00(temp_s2, sp));
        temp_s4 = func_003AFE58(func_003AFE58((u64 *)func_003B7740(temp_s2, 0), 0x47, 0x51001), 0x42, arg4);
        temp_s1 = D_00649DC4;
        temp_s0 = 0x800 - (temp_s1 / 2);
        temp_s3 = func_003B1248(0x7000, temp_s0 * 0x10, 0x02FFFFFF);
        void *packet = func_003B0A48(temp_s4, temp_s3, (func_003B1248(0x9000, (temp_s0 + temp_s1) * 0x10, 0x02FFFFFF)), func_003B11D0(arg0, arg1, arg2, arg3, 0));
        /* matching device: preserve the order of packet submission arguments. */
        register void *ctx asm("a0") = temp_s2;
        __asm__("" : "+r"(ctx) : "r"(packet));
        func_003B7798(ctx, packet);
    }
}
