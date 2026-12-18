#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_001043E8();
void func_00104470();
void func_00105378();
void func_00107D28();
void func_00107E28();
void func_00107FC0(void *);
void func_00108990(void *, f32);
_Bool func_00108AB8(void);
s32 func_0010BC3C(void);
void func_0010BCD0(void);
void func_0010CD14();
void func_0010CD64(void *, f32);
void func_0010CD9C();
void func_0010D040();
void func_0010EFE0();
f32 func_0010F7A8(s32, M2C_UNK, f32);
void func_00207F90();
void func_0020AD90();
void func_0020B0C4();
void func_0026CD6C(f32);
f32 func_002773D4();
extern M2C_UNK D_006A3F00;
extern M2C_UNK D_006BA8E8;
extern M2C_UNK D_006BA9A8;
extern M2C_UNK D_006BB038;
extern M2C_UNK D_006BB048;

/* matching device: pack the low lanes without converting to 128-bit arithmetic. */
#define EE_ppacw(a, b) ({ s128 xy; __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(a), "r"(b)); xy; })
void func_00455DCC(void *arg0) {
    u8 sp[0x10] __attribute__((aligned(16)));
    void *camera;
    s32 step;

    step = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        step = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (step) {
    default:
check_input:
        if (func_0010BC3C() != 0) {
            func_0010D040(arg0 + 0x260);
            func_0010D040(arg0 + 0x340);
            func_0010D040(arg0 + 0x420);
            func_0010CD9C(arg0 + 0xE00);
            func_00105378(arg0 + 0x1E0);
            func_00107FC0(M2C_FIELD(arg0, void **, 0x1D8));
            /* matching device: form the state ID before moving self. */
            register s32 state asm("a1") = 6;
            /* matching device: order the state load before the object move. */
            __asm__("" : "+r"(state), "+r"(arg0));
            func_001043E8(arg0, state, 1);
            func_00108990(&D_006BA8E8, 0);
            func_0010F7A8(M2C_FIELD(arg0, s32 *, 0xE0), 0, func_002773D4(M2C_FIELD(arg0, s32 *, 0xE0), 0, 0));
            func_0010F7A8(M2C_FIELD(arg0, s32 *, 0x1CC), 0, func_002773D4(M2C_FIELD(arg0, s32 *, 0xE0), 0, 0));
            /* matching device: keep the column argument in a2. */
            register s32 col asm("a2") = 0;
            /* matching device: retain the column register until the lookup. */
            __asm__("" : "+r"(col));
            func_0010F7A8(M2C_FIELD(arg0, s32 *, 0x1D0), 0, func_002773D4(M2C_FIELD(arg0, s32 *, 0xE0), 0, col));
            func_0026CD6C(0.2f);
        }
        break;
    case 0:
        if (func_00108AB8() == 0) {
            func_001043E8(arg0, 0, 1);
        } else {
            func_00104470(arg0, 1);
            func_0010BCD0();
            camera = _Znwj(0xF0);
            func_00107D28(camera, &D_006A3F00, 3, &D_006BB038);
            M2C_FIELD(arg0, void **, 0x1D8) = camera;
            func_00107E28(camera, 1);
            func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BA9A8);
            func_0010EFE0(M2C_FIELD(arg0, s32 *, 0x1CC), &D_006BA9A8);
            func_0010EFE0(M2C_FIELD(arg0, s32 *, 0x1D0), &D_006BA9A8);
            f32 one = 1.0f;
            M2C_FIELD(arg0, s128 *, 0x100) = EE_ppacw(EE_ppacw(0.0f, one), EE_ppacw(0.0f, 0.0f));
            func_00207F90(arg0 + 0x1E0);
            func_0020AD90(sp, 7, 0, 0, 0);
            func_0020B0C4(M2C_FIELD(sp, s32 *, 0x0));
            func_0010CD14(arg0 + 0x260);
            func_0010CD14(arg0 + 0x340);
            func_0010CD14(arg0 + 0x420);
            func_0010CD64(arg0 + 0xE00, 1.5f);
            goto check_input;
        }
        break;
    case 2:
        func_0010CD14(arg0 + 0xD80);
        func_00105378(arg0 + 0x1E0);
        func_00107FC0(M2C_FIELD(arg0, void **, 0x1D8));
        func_001043E8(arg0, 6, 1);
        func_00108990(&D_006BA8E8, 0);
        func_0026CD6C(0.2f);
        goto check_input;
    case 1:
        func_00108990(&D_006BB048, 0);
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, u8 *, 0x78) = (u8) step;
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
        goto check_input;
    }
}
