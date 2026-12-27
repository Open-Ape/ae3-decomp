/* matching device: -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"
#include "game/enemies/GroundGenerator.h"

struct X { u8 pad[0x38]; s32 *a; s32 n; };
struct Q { u8 pad[0x20]; s32 h20; s32 h24; bool b28; u8 pad2; u8 b2A; };
extern "C" int enemy_ActionMachine_dispatch(void *, s32);

/* Inlining keeps the table bound in a register. */
static inline s32 TableGet(X *x, s32 i)
{
    if (i < x->n) {
        return x->a[i];
    }
    return 0;
}

static inline void SetB(bool &d, bool v) { d = v; }

/* Requests the generation animation without a completion callback when the generator enters Generation. */
extern "C" s32 GroundGenerator_enterGeneration(GroundGenerator *p)
{
    Q *q = (Q *)&p->unknown_450;
    s32 v = TableGet((X *)p->first, 7);
    q->h20 = v;
    q->h24 = 0;
    p->unknown_484 = 0;
    SetB(q->b28, true);
    /* matching device: materialize the second flag separately. */
    register int on asm("t7");
    asm("li %0,1" : "=r"(on));
    q->b2A = (u8)on;
    enemy_ActionMachine_dispatch((u8 *)&p->ctrl, 3);
    return 0;
}
