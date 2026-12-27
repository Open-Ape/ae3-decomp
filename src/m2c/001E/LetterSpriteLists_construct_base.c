#include "common.h"
#ifdef VERSION_SCPS_15096
typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; } Unk1EAB7C;
#else
typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; f32 unk10; } Unk1EAB7C;
#endif
s32 LetterSpriteLists_makeLists(Unk1EAB7C *p);
s32 LetterSpriteLists_clear(Unk1EAB7C *p);



/* Makes the 200 empty lists for the letters of a font; copy for derived classes, which nothing calls. */
void LetterSpriteLists_construct_base(Unk1EAB7C *p)
{
    s32 pad[4]; /* unused local: keeps the 32-byte frame and the jal */
    p->unk4 = 0;
    p->unk8 = 0;
#ifndef VERSION_SCPS_15096
    p->unk10 = 2.0f;
#endif
    p->unkC = 0;
    p->unk0 = 0;
    LetterSpriteLists_makeLists(p);
    LetterSpriteLists_clear(p);
}
