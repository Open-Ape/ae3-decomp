#include "common.h"

typedef struct { void *vt; u8 pad[0x54]; u8 flag; s32 i5C, i60, i64, i68, i6C; u8 params[0x40]; u8 end; } S;
void func_005D9B64(void *);
extern u8 D_007182D0[], D_006B4F68[];
void *_Znwj(u32);
void func_0020AE70(S *, void *, s32, s32, s32);

S *func_003767F8(s32 a) {
    /* matching device: preserve the unused 16-byte stack slot. */
    u8 scratch[16];
    S *p = _Znwj(0xC0);
    func_0020AE70(p, D_007182D0, 0xC0, a, 5);
    p->flag = 0;
    p->i5C = 0;
    p->i60 = 0;
    p->vt = D_006B4F68;
    p->i64 = 0;
    p->i68 = 0;
    p->i6C = 0;
    func_005D9B64(p->params);
    p->end = 0;
    return p;
}
