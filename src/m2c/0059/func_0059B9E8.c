#include "common.h"
#include "m2c_macros.h"
void func_00441F40(void *);
extern f32 D_00635484;
extern void *D_00697204;
extern void **D_00697CF0;
extern void *D_00697CF4;
extern s128 D_0070EA30;

void func_0059B9E8(void) {
    u8 sp[0x40] __attribute__((aligned(16)));
    u8 temp_t6;
    u8 * temp_v0;

    temp_v0 = M2C_FIELD(*D_00697CF0, void *(**)(void **, s128), 8)(D_00697CF0, D_0070EA30);
    if (temp_v0 != NULL) {
        func_00441F40(sp);
        temp_t6 = M2C_FIELD(temp_v0, u8 *, 0);
        M2C_FIELD(temp_v0, u8 *, 0) = 0;
        if (temp_t6 != 0) {
            M2C_FIELD(sp, s128 *, 0x0) = M2C_FIELD(temp_v0, s128 *, 0x30);
            M2C_FIELD(sp, s128 *, 0x10) = M2C_FIELD(temp_v0, s128 *, 0x40);
            M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(temp_v0, s128 *, 0x50);
            M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(temp_v0, s128 *, 0x60);
        }
        /* matching device: keep the second flag test after the matrix copy. */
        __asm__("" : "+r"(temp_t6));
        if (temp_t6 != 0) {
            M2C_FIELD(D_00697204, s32 *, 0x84) = (s32) M2C_FIELD(D_00697204, s32 *, 0x80);
            M2C_FIELD(D_00697204, s32 *, 0x88) = (s32) (M2C_FIELD(D_00697CF4, f32 *, 0xB0) * D_00635484);
        }
    }
}
