/* matching device: -fno-schedule-insns keeps the two branch arguments in order. */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

typedef struct { s128 a, b; } Name;
void *_Znwj(u32);
void func_00108990(s32 *, f32);
void func_0010DB3C(s32, s32);
void func_001109B4(void);
void boss_Manager_construct_base(void *, void *);
void *func_00207F78(void);
s32 func_00271764(void);
Name Octaword_fromText(const char *);
s32 func_003713F8(void *, const Name *);
void func_00371424(s32 *, s32, s32);
void boss_LiftField_construct(void *);
void boss_Specter_construct(void *);
void boss_StartDemoSP1_construct(void *);
void boss_StartDemoSP2_construct(u8 *);

extern s32 D_00630FD0, boss_Manager_006A4CF8_vtable;
extern const char D_006C00A8[], D_006C00B8[], D_006C00E0[];
extern s32 D_006C00C8, D_006C00D0;

void boss_Manager_006A4CF8_construct(void *self, void *parent) {
    Name keys[2];
    /* matching device: prepare the string pointer in a0 before the shared call. */
    register s32 *message asm("a0");
    s32 table;
    s32 seen;
    s32 target;
    void *object;
    void *other;
    s32 sameFirst;
    s32 sameSecond;
    /* matching device: pin first to its original register. */
    register void *first asm("s0");
    /* matching device: pin second to its original register. */
    register void *second asm("s0");

    boss_Manager_construct_base(self, parent);
#ifndef VERSION_SCPS_15096
    M2C_FIELD(self, void **, 0x5C) = 0;
#endif
    M2C_FIELD(self, s32 **, 0) = &boss_Manager_006A4CF8_vtable;
    func_001109B4();
    first = func_00207F78();

    keys[0] = Octaword_fromText(D_006C00A8);
    sameFirst = 0;
    if (EQ128((s128) M2C_FIELD(first, s128 *, 0), keys[0].a) != 0) {
        sameFirst = EQ128((s128) M2C_FIELD(first, s128 *, 0x10), keys[0].b) != 0;
    }
    if (sameFirst & 0xFF) {
        table = func_00271764();
        keys[1] = Octaword_fromText(D_006C00B8);
        seen = func_003713F8((void *)table, &keys[1]) & 0xFF;
        target = func_00271764();
        keys[1] = Octaword_fromText(D_006C00B8);
        func_00371424((s32 *)target, (s32)&keys[1], 1);
        if (seen == 0) {
            boss_StartDemoSP1_construct(_Znwj(0x830));
            message = &D_006C00C8;
            /* matching device: keep the zero argument in f12 through the branch. */
            register f32 zero asm("$f12") = 0.0f;
            __asm__("" : "+f"(zero));
            func_00108990(message, zero);
        } else {
            object = _Znwj(0x2DE0);
            boss_Specter_construct(object);
            M2C_FIELD(self, void **, 0x5C) = object;
            message = &D_006C00D0;
            /* matching device: keep the zero argument in f12 through the branch. */
            register f32 zero asm("$f12") = 0.0f;
            __asm__("" : "+f"(zero));
            func_00108990(message, zero);
        }
    } else {
        second = func_00207F78();

        keys[1] = Octaword_fromText(D_006C00E0);
        sameSecond = 0;
        if (EQ128((s128) M2C_FIELD(second, s128 *, 0), keys[1].a) != 0) {
            sameSecond = EQ128((s128) M2C_FIELD(second, s128 *, 0x10), keys[1].b) != 0;
        }
        if (sameSecond & 0xFF) {
            other = _Znwj(0x2DE0);
            boss_Specter_construct(other);
            M2C_FIELD(self, void **, 0x5C) = other;
            func_00108990(&D_006C00D0, 0.0f);
            boss_StartDemoSP2_construct(_Znwj(0xAC0));
            boss_LiftField_construct(_Znwj(0x420));
        }
    }
    func_0010DB3C((s32)&D_00630FD0, 0x1E);
}
