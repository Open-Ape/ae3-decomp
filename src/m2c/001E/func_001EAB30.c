#include "common.h"
#ifdef VERSION_SCPS_15096
typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; } Unk1EAB7C;
#else
typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; f32 unk10; } Unk1EAB7C;
#endif
s32 func_001EAC28(Unk1EAB7C *p);
s32 func_001EABC8(Unk1EAB7C *p);



void func_001EAB30(Unk1EAB7C *p)
{
    s32 pad[4]; /* unused local: keeps the 32-byte frame and the jal */
    p->unk4 = 0;
    p->unk8 = 0;
#ifndef VERSION_SCPS_15096
    p->unk10 = 2.0f;
#endif
    p->unkC = 0;
    p->unk0 = 0;
    func_001EAC28(p);
    func_001EABC8(p);
}
