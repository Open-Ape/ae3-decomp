#include "common.h"

typedef struct S S;
typedef struct { u8 pad[0x10]; s32 (*f10)(S *); } VT;
struct S { VT *vt; u8 pad[0x20]; S *f24; u8 pad2; u8 b29; };
s32 PlayerState_changeTo(S *, s32);

s32 PlayerState_updateAll(S *p) {
    p->b29 = 0;
    if (p->f24 != NULL) {
        s32 r = PlayerState_changeTo(p, PlayerState_updateAll(p->f24));
        if (r != 0) {
            return r;
        }
    }
    return p->vt->f10(p);
}
