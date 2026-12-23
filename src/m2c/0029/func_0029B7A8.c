#include "common.h"
#include "m2c_macros.h"
s32 func_0020B944();
s32 func_0020BAE8();
void func_0020BD78(s32, s32, f32);
s32 Octaword_fromText();

void func_0029B7A8(void *arg0)
{
    u8 sp[0x20];
    s32 **temp_t7;
    s32 temp_v0;
    s32 var_s1;

    func_0020BD78(arg0 + 0x90, 0, 1.0f);
    var_s1 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) > 0) {
        do {
            temp_t7 = (var_s1 * 0x18) + M2C_FIELD(arg0, s32 *, 4);
            var_s1 += 1;
            Octaword_fromText(sp, *temp_t7);
            temp_v0 = func_0020BAE8(sp);
            if (temp_v0 != 0) {
                func_0020B944(temp_v0);
            }
        } while (var_s1 < M2C_FIELD(arg0, s32 *, 8));
    }
}
