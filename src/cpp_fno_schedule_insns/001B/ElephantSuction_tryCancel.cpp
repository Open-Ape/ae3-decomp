/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

struct X { u8 pad[0x148]; s32 h148; f32 f14C; s32 h150; f32 f154; f32 f158; u8 pad2[0xD]; u8 b169; u8 pad3[6]; s32 h170; };
struct B { u8 pad[0x38]; X *x; u8 pad2[0x428]; u8 a464[4]; };
struct S { u8 pad[4]; B *b; };
extern "C" s32 enemy_ActionMachine_dispatch(void *, s32);

static inline void Set(f32 &d, f32 v) { d = v; }

/* Breaks the sucking off: stops the motion of the trunk and the walk. */
extern "C" s32 ElephantSuction_tryCancel(S *p)
{
    B *b = p->b;
    X *x = b->x;
    x->h148 = -1;
    Set(x->f158, 0.0f);
    x->h170 = 1;
    x->b169 = 0;
    x->h150 = -1;
    Set(x->f154, 0.0f);
    Set(x->f14C, 0.0f);
    enemy_ActionMachine_dispatch(b->a464, 2);
    return 1;
}
