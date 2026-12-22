#include "common.h"

void func_001F071C();                     /* static */

typedef struct {
    s8 unk0;
#ifdef VERSION_SCPS_15096
    u8 pad1[15];
#else
    u8 pad1[7];
#endif
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} S_1F06B4;

void func_001F06B4(S_1F06B4 *arg0) {
    arg0->unk0 = 0;
    arg0->unk8 = 0;
    arg0->unkC = 0;
    arg0->unk10 = 0x64;
    arg0->unk14 = 0x64;
    func_001F071C(arg0);
}
