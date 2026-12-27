/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

static inline void Set(f32 &d, f32 v) { d = v; }

struct X {
    u8 pad[0x148]; s32 h148; f32 f14C; s32 h150; f32 f154; f32 f158; u8 pad2[0xD]; u8 b169; u8 pad3[6]; s32 h170;
    void Reset()
    {
        h148 = -1;
        Set(f158, 0.0f);
        h170 = 1;
        b169 = 0;
        h150 = -1;
        Set(f154, 0.0f);
        Set(f14C, 0.0f);
    }
};
struct B { u8 pad[0x38]; X *x; u8 pad2[0x428]; u8 a464[0x1BC]; u8 a620[4]; };
struct S { u8 pad[4]; B *b; };
extern "C" s32 enemy_ActionMachine_dispatch(void *, s32);

/* After the player is caught, resets the trunk motion, ends the move and requests the throw action. */
extern "C" s32 ElephantSuction_tryComplete(S *p)
{
    B *b = p->b;
    b->x->Reset();
    enemy_ActionMachine_dispatch(b->a464, 2);
    enemy_ActionMachine_dispatch(p->b->a620, 3);
    return 1;
}
