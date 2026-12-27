#include "common.h"

struct X { u8 pad[0x6E0]; f32 f6E0; u8 pad2[0x10]; f32 f6F4; };
struct S { u8 pad[4]; X *x; };

static inline void Set(f32 &d, f32 v) { d = v; }

/* Accepts the turn and sets a target half a revolution from the current angle. */
extern "C" s32 ShieldRobotTurn_tryStart(S *p)
{
    X *x = p->x;
    f32 v = x->f6E0;
    Set(x->f6F4, v + (v < 0.0f ? 3.141592741f : -3.141592741f));
    return 1;
}
