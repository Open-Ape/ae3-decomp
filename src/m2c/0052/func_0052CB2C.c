#include "common.h"
s32 func_0020B944();
s32 func_0020BAE8();
void func_0020BD78(s32, s32, f32);
s32 Octaword_fromText();
extern s32 D_006F17A0;

void func_0052CB2C(s32 arg0)
{
    u8 sp[0x20];
    s32 temp_v0;

    func_0020BD78(arg0 + 0x90, 0, 1.0f);
    Octaword_fromText(sp, &D_006F17A0);
    temp_v0 = func_0020BAE8(sp);
    if (temp_v0 != 0) {
        func_0020B944(temp_v0);
    }
}
