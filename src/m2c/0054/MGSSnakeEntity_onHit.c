#include "common.h"
#include "m2c_macros.h"
void func_00208260(s32);
char *func_002BF008(void);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
M2C_UNK func_0036252C(void *, s128, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32);
f32 func_0054F360(void *, void *, f32);
extern M2C_UNK D_006FCF00;
extern M2C_UNK D_006FCF10;
extern M2C_UNK D_006FCF28;
extern M2C_UNK D_006FCF38;
extern M2C_UNK D_006FCF50;
extern M2C_UNK D_006FCF68;
extern M2C_UNK D_006FCF78;

s32 MGSSnakeEntity_onHit(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    Name name;
    f32 temp_f2;
    s32 var_v0;

    var_v0 = 0;
    temp_f2 = M2C_FIELD(arg3, f32 *, 0x20);
    if (!(M2C_FIELD(arg0, f32 *, 0x88) > 0.0f)) {
        if (temp_f2 < 10.0f) {
            name = Octaword_fromText((const char *)&D_006FCF00);
            M2C_FIELD(arg0, f32 *, 0x88) = func_0054F360(arg0, &name, 1.0f);
            name = Octaword_fromText((const char *)&D_006FCF10);
            func_0036252C(&name, M2C_FIELD(arg0, s128 *, 0x60), 0x40, 0x40, 0, 0, 0, 1.0f);
        } else if (temp_f2 < 20.0f) {
            name = Octaword_fromText((const char *)&D_006FCF28);
            M2C_FIELD(arg0, f32 *, 0x88) = func_0054F360(arg0, &name, 1.0f);
            name = Octaword_fromText((const char *)&D_006FCF38);
            func_0036252C(&name, M2C_FIELD(arg0, s128 *, 0x60), 0x40, 0x40, 0, 0, 0, 1.0f);
        } else if (temp_f2 <= 30.0f) {
            name = Octaword_fromText((const char *)&D_006FCF50);
            func_0036252C(&name, M2C_FIELD(arg0, s128 *, 0x60), 0x40, 0x40, 0, 0, 0, 1.0f);
            name = Octaword_fromText((const char *)&D_006FCF68);
            M2C_FIELD(arg0, f32 *, 0x88) = func_0054F360(arg0, &name, 1.0f);
        } else {
            name = Octaword_fromText((const char *)&D_006FCF68);
            M2C_FIELD(arg0, f32 *, 0x88) = func_0054F360(arg0, &name, 1.0f);
            name = Octaword_fromText((const char *)&D_006FCF78);
            func_0036252C(&name, M2C_FIELD(arg0, s128 *, 0x60), 0x40, 0x40, 0, 0, 0, 1.0f);
            func_002BF008();
            func_00208260(1);
        }
        var_v0 = 1;
    }
    return var_v0;
}
