#include "common.h"
#include "m2c_macros.h"

void * BulletEntity_006AEAB8_create();
M2C_UNK func_002C6BB0();
typedef struct { s128 lo, hi; } Name;
Name Octaword_fromText(const char *);
extern f32 D_00635488;
extern M2C_UNK D_006FACC0;
extern M2C_UNK D_006FACD0;

void func_002C6DA0(void *arg0) {
    Name name;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_t6;
    void *var_s0;
    void *var_s1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x248);
    if (!(temp_f1 < 0.0f)) {
        var_s0 = arg0;
        var_s1 = arg0;
        M2C_FIELD(arg0, f32 *, 0x248) = (f32) (temp_f1 - D_00635488);
        func_002C6BB0(arg0);
        var_t6 = 0;
loop_2:
        temp_f1_2 = M2C_FIELD(var_s0, f32 *, 0x24C);
        if (temp_f1_2 < 0.0f) {
            name = Octaword_fromText((const char *)&D_006FACC0);
            BulletEntity_006AEAB8_create(&name, &D_006FACD0, M2C_FIELD(var_s1, s128 *, 0x130), M2C_FIELD(var_s1, s128 *, 0x100), M2C_FIELD(arg0, s32 *, 0x200));
            M2C_FIELD(var_s0, f32 *, 0x24C) = 0.4f;
        } else {
            var_t6 += 1;
            var_s1 += 0x10;
            M2C_FIELD(var_s0, f32 *, 0x24C) = (f32) (temp_f1_2 - D_00635488);
            var_s0 += 4;
            if (var_t6 >= 3) {

            } else {
                goto loop_2;
            }
        }
    }
}
