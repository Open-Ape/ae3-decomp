#include "common.h"

typedef struct { void *vt; u8 pad[0x58]; s32 i5C; s32 i60; u8 pad2[0xC]; } S;
extern S *D_00693A58;
extern u8 D_006FA680[], D_006B0610[];
void *_Znwj(u32);
void func_0020AE70(S *, void *, s32, s32, s32);

S *func_002C4810(s32 a) {
    S *p = _Znwj(0x70);
    func_0020AE70(p, D_006FA680, 0x70, a, 8);
    p->i5C = 0;
    p->i60 = 0;
    p->vt = D_006B0610;
    if (D_00693A58 == NULL) {
        D_00693A58 = p;
    }
    return p;
}
