#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
M2C_UNK AttrVolumes_addBox();
typedef struct { s128 v[4]; } Matrix;
Matrix *Matrix_fromQuaternion(void *, s128);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void Matrix_construct();
extern M2C_UNK D_007159C0;
extern M2C_UNK D_007159D0;
extern M2C_UNK D_007159E0;
extern M2C_UNK D_007159F0;

/* Enters the box of the object as a volume of its kind, water by default, and clears the flag for changes. */
void AttrVolSwitchVolumeSource_addVolumes(void *arg0, s32 arg1) {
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
    Matrix_construct((sp + 0x40));
    temp_v0 = Matrix_fromQuaternion((sp + 0x40), temp_s0);
    *(Matrix *)sp = *temp_v0;
    temp_s0_2 = M2C_FIELD(arg0, void **, 4);
    *(Name *)((sp + 0x80)) = Octaword_fromText((const char *)&D_007159C0);
    var_t5 = 0;
    if (sameName(M2C_FIELD(temp_s0_2, s128 *, 0xD0), M2C_FIELD(sp, s128 *, 0x80))) {
        var_t5 = sameName(M2C_FIELD(temp_s0_2, s128 *, 0xE0), M2C_FIELD(sp, s128 *, 0x90)) != 0;
    }
    var_a4 = 1;
    if (!(var_t5 & 0xFF)) {
        temp_s0_3 = M2C_FIELD(arg0, void **, 4);
        *(Name *)((sp + 0xA0)) = Octaword_fromText((const char *)&D_007159D0);
        var_t5_2 = 0;
        if (sameName(M2C_FIELD(temp_s0_3, s128 *, 0xD0), M2C_FIELD(sp, s128 *, 0xA0))) {
            var_t5_2 = sameName(M2C_FIELD(temp_s0_3, s128 *, 0xE0), M2C_FIELD(sp, s128 *, 0xB0)) != 0;
        }
        var_a4 = 0;
        if (!(var_t5_2 & 0xFF)) {
            temp_s0_4 = M2C_FIELD(arg0, void **, 4);
            *(Name *)((sp + 0xC0)) = Octaword_fromText((const char *)&D_007159E0);
            var_t5_3 = 0;
            if (sameName(M2C_FIELD(temp_s0_4, s128 *, 0xD0), M2C_FIELD(sp, s128 *, 0xC0))) {
                var_t5_3 = sameName(M2C_FIELD(temp_s0_4, s128 *, 0xE0), M2C_FIELD(sp, s128 *, 0xD0)) != 0;
            }
            var_t6 = 2;
            if (!(var_t5_3 & 0xFF)) {
                temp_s0_5 = M2C_FIELD(arg0, void **, 4);
                *(Name *)((sp + 0xE0)) = Octaword_fromText((const char *)&D_007159F0);
                var_t5_4 = 0;
                if (sameName(M2C_FIELD(temp_s0_5, s128 *, 0xD0), M2C_FIELD(sp, s128 *, 0xE0))) {
                    var_t5_4 = sameName(M2C_FIELD(temp_s0_5, s128 *, 0xE0), M2C_FIELD(sp, s128 *, 0xF0)) != 0;
                }
                s32 choice = 4;
                if (!var_t5_4) choice = 1;
                var_t6 = choice;
            }
            var_a4 = var_t6;
        }
    }
    AttrVolumes_addBox(arg1, M2C_FIELD(arg0, s128 *, 0x10), sp, M2C_FIELD(arg0, s128 *, 0x20), var_a4);
    M2C_FIELD(arg0, s8 *, 8) = 0;
}
