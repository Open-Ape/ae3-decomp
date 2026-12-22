/* matching device: disable sibling calls to share the state transition epilogue. */
#include "common.h"
#include "m2c_macros.h"
void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010EFE0(void *, const void *);
void func_00277118(void *, u32, f32);
s32 func_0036F508();
extern M2C_UNK D_00698E48;
extern M2C_UNK D_006B8520;
extern M2C_UNK D_006B8528;

/* The controller starts at zero in Japan. The later parts also
 * lose 0x20 bytes before the extra models. */
#ifdef VERSION_SCPS_15096
#define PART(offset) (self + ((offset) < 0x210 ? (offset) - 0x10 : (offset) - 0x30))
#else
#define PART(offset) (self + (offset))
#endif
#define BOSS_FIELD(type, offset) M2C_FIELD(PART(offset), type, 0)

void func_00447240(void *self) {
    /* matching device: retain group in s1 across calls. */
    register void *group asm("s1");
    void *controller;
    s32 state;
    void *first;


    state = -1;
    if (BOSS_FIELD(u8 *, 0x88) == 0) {
        if (!(BOSS_FIELD(f32 *, 0x7C) > 0.0f)) {
            state = BOSS_FIELD(s32 *, 0x70);
        }
    }
    switch (state) {
    case -1:
        break;
    case 0:
        controller = PART(0x10);
        group = PART(0x1CE0);
        func_0010CD9C(PART(0x1740));
        func_0010CD9C(PART(0x17C0));
        func_0010CD14(PART(0xAB0));
        first = BOSS_FIELD(void **, 0xF0);
        BOSS_FIELD(f32 *, 0x8C) = 2.0f;
        M2C_FIELD(first, f32 *, 0x114) = 0.25f;
        M2C_FIELD(BOSS_FIELD(void **, 0x210), f32 *, 0x114) = 0.25f;
        M2C_FIELD(BOSS_FIELD(void **, 0x214), f32 *, 0x114) = 0.25f;
        func_00277118(first, 0, 1.0f);
        func_00277118(BOSS_FIELD(void **, 0x210), 0, 1.0f);
        func_00277118(BOSS_FIELD(void **, 0x214), 0, 1.0f);
        func_0010EFE0(BOSS_FIELD(void **, 0xF0), &D_006B8520);
        func_0010EFE0(BOSS_FIELD(void **, 0x210), &D_006B8520);
        func_0010EFE0(BOSS_FIELD(void **, 0x214), &D_006B8520);
        M2C_FIELD(BOSS_FIELD(void **, 0xF0), f32 *, 0x114) = 0.083333f;
        M2C_FIELD(BOSS_FIELD(void **, 0x214), f32 *, 0x114) = 0.083333f;
        /* matching device: keep the shared zero in the second float register. */
        register f32 zero asm("$f1") = 0.0f;
        BOSS_FIELD(f32 *, 0x1BC4) = zero;
        BOSS_FIELD(f32 *, 0xA0) = 0.2f;
        BOSS_FIELD(f32 *, 0x9C) = (f32) BOSS_FIELD(f32 *, 0x1DB4);
        BOSS_FIELD(f32 *, 0x1BC8) = zero;
        BOSS_FIELD(f32 *, 0x1BD8) = zero;
        BOSS_FIELD(f32 *, 0x1BDC) = zero;
        func_00104470(controller, 1);
        func_0010A744(group, 0);
        func_0010A73C(group, 0);
        BOSS_FIELD(s32 *, 0x84) = 0;
        BOSS_FIELD(u8 *, 0x88) = 1U;
        func_0010CD14(PART(0x15C0));
        func_0010CD64(PART(0x19C0), 0.3f);
        break;
    case 1:
        func_00104470(PART(0x10), 1);
        BOSS_FIELD(f32 *, 0x7C) = 0.5f;
        break;
    case 2:
        group = PART(0x10);
        func_0010EFE0(BOSS_FIELD(void **, 0xF0), &D_006B8528);
        func_0010EFE0(BOSS_FIELD(void **, 0x210), &D_006B8528);
        func_0010EFE0(BOSS_FIELD(void **, 0x214), &D_006B8528);
        func_0010CD14(PART(0x1640));
        func_00104470(group, 1);
        BOSS_FIELD(s32 *, 0x84) = 0;
        BOSS_FIELD(u8 *, 0x88) = 1U;
        break;
    case 3:
        if (func_0036F508(&D_00698E48, 0, 0x64) < 0x14) {
            func_001043E8(PART(0x10), 8, 1);
        } else {
            func_001043E8(PART(0x10), 6, 1);
        }
        break;
    }
}
