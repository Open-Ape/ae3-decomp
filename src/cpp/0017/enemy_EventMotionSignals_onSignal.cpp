#include "common.h"
#include "name_compare.h"

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    u64 n = nameDifference(a, b);
    s32 result;
    /* matching device: test the full 64-bit mask and keep t6 free until the test completes. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n) : "t6");
    return result;
}

struct Name {
    s128 lo, hi;
    bool operator==(const Name &n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

/* Inferred from the two receivers selected by the name comparison. */
struct Receiver {
    u8 pad[8];
    void *fallback;
    void *selected;
};

extern "C" {
/* matching device: the returned name is written through an explicit pointer. */
void Octaword_fromText(Name *, const char *);
s32 enemy_event_motion_Machine_dispatch(void *, s32);
void GroundEnemy_processMotionCommand(void *, s32, const char **);
extern const Name D_006CE5D0;
}

/* An ONESHOT signal tells the motion machine the motion is over, while other signals go to the enemy's command
 * processor. */
extern "C" void enemy_EventMotionSignals_onSignal(Receiver *self, s32, s32 count, const char **args)
{
    Name name, expected;
    Octaword_fromText(&name, args[0]);
    expected = D_006CE5D0;
    if (name == expected)
        enemy_event_motion_Machine_dispatch(self->selected, 2);
    else
        GroundEnemy_processMotionCommand(self->fallback, count, args);
}
