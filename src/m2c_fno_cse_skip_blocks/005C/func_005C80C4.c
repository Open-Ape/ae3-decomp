/* matching device: -Os -G0 -fno-cse-skip-blocks for instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
void func_0023C898(void *, f32);
f32 func_0023CAE8(s32, s32);
f32 func_0037A6E4(f32 *);
void func_0037A738(f32 *, f32);
M2C_UNK func_0037F978(void *, s32, void *);
char *func_0037FF04(char *);
char *func_0037FF10(char *);
void func_005C8738(void *);
void func_005C88A0(void *);
void func_005C89DC(void *);
extern const f32 D_00635488;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_005C80C4(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    f32 temp_f20;
    s32 temp_a1;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s3;
    s32 var_s4;
    s32 var_t6;
    void *temp_s1;
    void *temp_t7;
    void *temp_v0;
    void *temp_v0_2;

    M2C_FIELD(arg0, s32 *, 0x720) = (s32) (M2C_FIELD(arg0, s32 *, 0x720) + 1);
    M2C_FIELD(arg0, f32 *, 0x3B0) = (f32) (M2C_FIELD(arg0, f32 *, 0x3B0) + D_00635488);
    M2C_FIELD(arg0, f32 *, 0x3B4) = (f32) (M2C_FIELD(arg0, f32 *, 0x3B4) + D_00635488);
    func_0037A738(arg0 + 0x454, 1.0f);
    temp_a1 = M2C_FIELD(arg0, s32 *, 0x3C4);
    if (temp_a1 != 0) {
        func_0037F978(sp, temp_a1, arg0 + 0x410);
        temp_v0 = func_0037FF10((char *)M2C_FIELD(arg0, s32 *, 0x3C4));
        M2C_FIELD(arg0, s128 *, 0x3D0) = (s128) M2C_FIELD(temp_v0, s128 *, 0);
        M2C_FIELD(arg0, s128 *, 0x3E0) = (s128) M2C_FIELD(temp_v0, s128 *, 0x10);
        M2C_FIELD(arg0, s128 *, 0x3F0) = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
        M2C_FIELD(arg0, s128 *, 0x400) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
        temp_v0_2 = func_0037FF04((char *)M2C_FIELD(arg0, s32 *, 0x3C4));
        M2C_FIELD(arg0, s128 *, 0x410) = (s128) M2C_FIELD(temp_v0_2, s128 *, 0);
        M2C_FIELD(arg0, s128 *, 0x420) = (s128) M2C_FIELD(temp_v0_2, s128 *, 0x10);
        M2C_FIELD(arg0, s128 *, 0x430) = (s128) M2C_FIELD(temp_v0_2, s128 *, 0x20);
        M2C_FIELD(arg0, s128 *, 0x440) = (s128) M2C_FIELD(temp_v0_2, s128 *, 0x30);
    }
    var_t6 = 1;
    if (M2C_FIELD(arg0, u8 *, 0x1C0) == 0) {
        var_t6 = (M2C_FIELD(arg0, u8 *, 0x240) == 0) ? 0 : 2;
    }
    switch (var_t6) {                               /* irregular */
    case 0:
        func_005C88A0(arg0);
        temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x26C), s32 *, 0xFC);
        func_0023C898((void *)temp_s0, EE_fmaxx((f32) M2C_FIELD(arg0, f32 *, 0x2B4), 0.0f));
        temp_f20 = M2C_FIELD(arg0, f32 *, 0x2B4) + D_00635488;
        M2C_FIELD(arg0, f32 *, 0x2B4) = EE_fminn(temp_f20, func_0023CAE8(temp_s0, 0));
        break;
    case 2:
        func_005C89DC(arg0);
        temp_t7 = M2C_FIELD(arg0, void **, 0x26C);
        if (temp_t7 != NULL) {
            func_0023C898((void *)M2C_FIELD(temp_t7, s32 *, 0xFC), EE_fmaxx((f32) M2C_FIELD(arg0, f32 *, 0x2B4), 0.0f));
        }
        break;
    case 1:
        temp_s3 = 1;
        if (M2C_FIELD(arg0, s32 *, 0x720) == 1)
            temp_s3 = 100;
        var_s4 = 0;
        if (temp_s3 != 0) {
            do {
                temp_s1 = arg0 + 0x464;
                func_005C8738(arg0);
                /* matching device: keep the counter increment after the call. */
                while (0) {}
                var_s4 += 1;
                temp_s0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C0), s32 *, 0xFC);
                func_0023C898((void *)temp_s0_2, func_0037A6E4(temp_s1));
                temp_s0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x26C), s32 *, 0xFC);
                func_0023C898((void *)temp_s0_3, func_0037A6E4(temp_s1));
            } while (var_s4 < temp_s3);
        }
        break;
    }
}
