#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { u128 a, b; } N;
typedef struct { u8 pad[0xA2]; u8 hA2; u8 pad2; s32 hA4; } O;
typedef struct { u8 pad[0x14]; u8 *h14; u8 pad2[0xC]; O *h24; u8 pad3[0x4C4]; s32 h4EC; } S;
extern N D_00732F80;
s32 func_00275FF8(O *);
typedef struct { f32 x, y, z, w; } R;
void func_0016563C(R *, N *, s32);
void func_0027651C(O *, s32);
s32 func_00271764(void);
void func_00371424(s32, void *, s32);

void func_00195DA0(s32 a, s32 b, S *s) {
    R r;
    N n = D_00732F80;
    O *o = s->h24;
    func_0016563C(&r, &n, func_00275FF8(o));
    if (s->h4EC == 0) {
        func_0027651C(o, 0);
        o->hA4 = 0;
        o->hA2 = 0;
        func_00371424(func_00271764(), s->h14 + 0x10, 1);
    }
}
