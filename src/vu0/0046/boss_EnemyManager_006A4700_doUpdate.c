#include "common.h"
#include "m2c_macros.h"
f32 func_001062DC();
u8 func_0010B1FC();
void * entities_find_0020B130();
void func_00285EEC(s128, void *, f32, f32);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
s32 func_0036F508();
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044BD5C();
M2C_UNK func_004695BC();
u8 func_00469838();
void func_004698A0();
Name *func_004698FC();
extern M2C_UNK D_00698E48;
typedef struct { const char *item[4]; } Keys;
extern const Keys D_006BDF30;

typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }

void boss_EnemyManager_006A4700_doUpdate(void *self) {
    /* matching device: retain the owner in s2 while iterating over keys. */
    register void *arg0 asm("s2") = self;
    u8 sp[0x70] __attribute__((aligned(16)));
    u8 *var_s3;
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f1;
    s128 temp_s0;
    s128 temp_t7;
    s32 var_s4;
    /* matching device: preserve the ascending loop counter. */
    register s32 var_s5 asm("s5");
    void *temp_s0_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    if (func_0010B1FC() != 0) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x180) + M2C_FIELD(arg0, f32 *, 0x120);
        /* matching device: retain the owner across key iteration. */
        __asm__("" : "+r"(arg0));
        M2C_FIELD(arg0, f32 *, 0x180) = temp_f0;
        if (temp_f0 >= 3.0f) {
            M2C_FIELD(arg0, f32 *, 0x180) = 0.0f;
            func_004698FC((sp + 0x0), arg0, func_0036F508(&D_00698E48, 0, 6));
            s128 lo = M2C_FIELD(sp, s128 *, 0);
            s128 hi = M2C_FIELD(sp, s128 *, 0x10);
            M2C_FIELD(arg0, s128 *, 0x160) = lo;
            M2C_FIELD(arg0, s128 *, 0x170) = hi;
        }
        var_s5 = 0;
        var_s3 = (sp + 0x0);
        var_s4 = 0;
        M2C_FIELD(sp, Keys *, 0x20) = D_006BDF30;
        /* matching device: keep the key counter ascending. */
        __asm__("" : "+r"(var_s5));
        do {
            if (func_00469838(arg0, M2C_FIELD(var_s3, s32 *, 0x20)) != 0) {
                *(Name *)((sp + 0x30)) = Octaword_fromText((const char *)M2C_FIELD(var_s3, s32 *, 0x20));
                temp_v0 = entities_find_0020B130((sp + 0x30));
                var_f0 = 0.0f;
                if (temp_v0 != NULL) {
                    temp_t7 = M2C_FIELD(temp_v0, s128 *, 0x30);
                    M2C_FIELD(sp, s128 **, 0x50) = (s128 *)(sp + 0x60);
                    M2C_FIELD(sp, s128 *, 0x60) = temp_t7;
                    M2C_FIELD(sp, s32 *, 0x54) = 1;
                    var_f0 = func_0044BD5C(temp_t7, 1);
                }
                if (var_f0 == 0.0f) {
                    *(Name *)((sp + 0x0)) = Octaword_fromText((const char *)M2C_FIELD(var_s3, s32 *, 0x20));
                    temp_v0_2 = entities_find_0020B130((sp + 0x0));
                    if (temp_v0_2 != NULL) {
                        temp_s0 = M2C_FIELD(temp_v0_2, s128 *, 0x30);
                        func_00285EEC(EE_qmfc2_ni(EE_vadd_xyzw(EE_qmtc2_ni(temp_s0), EE_qmtc2_ni(func_0044BD3C(0, 1.0f, 0, 0)))), temp_v0_2, 6.0f, 20.0f);
                    }
                    *(Name *)((sp + 0x0)) = Octaword_fromText((const char *)M2C_FIELD(var_s3, s32 *, 0x20));
                    temp_v0_3 = entities_find_0020B130((sp + 0x0));
                    var_f1 = 2000000.0f;
                    if (temp_v0_3 != NULL) {
                        var_f1 = func_001062DC(M2C_FIELD(temp_v0_3, s128 *, 0x30));
                    }
                    if (var_f1 < 30.0f) {
                        func_004698A0(arg0, M2C_FIELD(var_s3, s32 *, 0x20));
                    }
                }
            }
            *(Name *)((sp + 0x0)) = Octaword_fromText((const char *)M2C_FIELD(var_s3, s32 *, 0x20));
            if (entities_find_0020B130((sp + 0x0)) == NULL) {
                temp_s0_2 = (void *)((u32)var_s4 + (u32)arg0);
                temp_f1 = M2C_FIELD(temp_s0_2, f32 *, 0x134) + M2C_FIELD(arg0, f32 *, 0x120);
                M2C_FIELD(temp_s0_2, f32 *, 0x134) = temp_f1;
                if (temp_f1 >= 5.0f) {
                    func_004695BC(arg0, M2C_FIELD(var_s3, s32 *, 0x20));
                    M2C_FIELD(temp_s0_2, f32 *, 0x134) = 0.0f;
                }
            }
            var_s5 += 1;
            var_s3 += 4;
            var_s4 += 4;
        } while (var_s5 < 4);
    }
}
