#include "common.h"
#include "m2c_macros.h"
M2C_UNK func_002387EC();
typedef struct { s128 v[4]; } Matrix;
Matrix *func_00359E74(void *, s128);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void func_00441F40();
extern M2C_UNK D_007159C0;
extern M2C_UNK D_007159D0;
extern M2C_UNK D_007159E0;
extern M2C_UNK D_007159F0;

typedef int v4si __attribute__((vector_size(16)));

/* matching device: reduce the packed name comparison to a scalar. */
static inline int Equal(s128 lhs, s128 rhs) {
    v4si eq = __builtin_mips5900_pceqw((v4si)lhs, (v4si)rhs);
    int r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

void func_005BB5AC(void *arg0, s32 arg1) {
    u8 sp[0x100] __attribute__((aligned(16)));
    s32 var_a4;
    /* matching device: retain the last choice in t6 until the shared call. */
    register s32 var_t6 asm("t6");
    s128 temp_s0;
    s32 var_t5;
    s32 var_t5_2;
    s32 var_t5_3;
    s32 var_t5_4;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    Matrix *temp_v0;

    temp_s0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x3E0), s128 *, 0x10);
    func_00441F40((sp + 0x40));
    temp_v0 = func_00359E74((sp + 0x40), temp_s0);
    *(Matrix *)sp = *temp_v0;
    temp_s0_2 = M2C_FIELD(arg0, void **, 4);
    *(Name *)((sp + 0x80)) = Octaword_fromText((const char *)&D_007159C0);
    var_t5 = 0;
    if (Equal((s128) M2C_FIELD(temp_s0_2, s128 *, 0xD0), M2C_FIELD(sp, s128 *, 0x80)) != 0) {
        var_t5 = Equal((s128) M2C_FIELD(temp_s0_2, s128 *, 0xE0), M2C_FIELD(sp, s128 *, 0x90)) != 0;
    }
    var_a4 = 1;
    if (!(var_t5 & 0xFF)) {
        temp_s0_3 = M2C_FIELD(arg0, void **, 4);
        *(Name *)((sp + 0xA0)) = Octaword_fromText((const char *)&D_007159D0);
        var_t5_2 = 0;
        if (Equal((s128) M2C_FIELD(temp_s0_3, s128 *, 0xD0), M2C_FIELD(sp, s128 *, 0xA0)) != 0) {
            var_t5_2 = Equal((s128) M2C_FIELD(temp_s0_3, s128 *, 0xE0), M2C_FIELD(sp, s128 *, 0xB0)) != 0;
        }
        var_a4 = 0;
        if (!(var_t5_2 & 0xFF)) {
            temp_s0_4 = M2C_FIELD(arg0, void **, 4);
            *(Name *)((sp + 0xC0)) = Octaword_fromText((const char *)&D_007159E0);
            var_t5_3 = 0;
            if (Equal((s128) M2C_FIELD(temp_s0_4, s128 *, 0xD0), M2C_FIELD(sp, s128 *, 0xC0)) != 0) {
                var_t5_3 = Equal((s128) M2C_FIELD(temp_s0_4, s128 *, 0xE0), M2C_FIELD(sp, s128 *, 0xD0)) != 0;
            }
            var_t6 = 2;
            if (!(var_t5_3 & 0xFF)) {
                temp_s0_5 = M2C_FIELD(arg0, void **, 4);
                *(Name *)((sp + 0xE0)) = Octaword_fromText((const char *)&D_007159F0);
                var_t5_4 = 0;
                if (Equal((s128) M2C_FIELD(temp_s0_5, s128 *, 0xD0), M2C_FIELD(sp, s128 *, 0xE0)) != 0) {
                    var_t5_4 = Equal((s128) M2C_FIELD(temp_s0_5, s128 *, 0xE0), M2C_FIELD(sp, s128 *, 0xF0)) != 0;
                }
                s32 choice = 4;
                if (!var_t5_4) choice = 1;
                var_t6 = choice;
            }
            var_a4 = var_t6;
        }
    }
    func_002387EC(arg1, M2C_FIELD(arg0, s128 *, 0x10), sp, M2C_FIELD(arg0, s128 *, 0x20), var_a4);
    M2C_FIELD(arg0, s8 *, 8) = 0;
}
