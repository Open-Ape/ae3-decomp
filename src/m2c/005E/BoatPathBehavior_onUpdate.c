#include "common.h"
#include "m2c_macros.h"
typedef struct Entry Entry;
typedef struct Key Key;
Entry *entities_find_0020B130(const Key *);
s32 func_0037FAF0(s32, f32);
f32 func_0037FE68();
void *func_0037FFC0();
f32 func_00380030();
extern s128 D_0071A0A0;

void BoatPathBehavior_onUpdate(void *arg0) {
    u8 sp[0x20];
    void **temp_v0;
    void *temp_v0_2;

    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + (M2C_FIELD(arg0, f32 *, 0x44) * func_00380030(M2C_FIELD(arg0, s32 *, 0x14)) * 0.03333333f));
    func_0037FFC0(sp, M2C_FIELD(arg0, s32 *, 0x14));
    temp_v0 = (void **)entities_find_0020B130((const Key *)sp);
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, void *(**)(void **, s128), 8)(temp_v0, D_0071A0A0);
        if (temp_v0_2 != NULL) {
            M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(temp_v0_2, f32 *, 0x10);
        }
    }
    if (func_0037FE68(M2C_FIELD(arg0, s32 *, 0x14)) < M2C_FIELD(arg0, f32 *, 0x40)) {
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) - func_0037FE68(M2C_FIELD(arg0, s32 *, 0x14)));
    }
    {
        s32 obj = M2C_FIELD(arg0, s32 *, 0x14);
        func_0037FAF0(obj, M2C_FIELD(arg0, f32 *, 0x40));
    }
}
