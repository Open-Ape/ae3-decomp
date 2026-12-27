#include "common.h"

struct S_00619890 {
    u8 pad[0x60];
    s16 a;
    s16 b;
    s32 c;
    s32 d;
    s32 e;
};

/* Sets up one jet of the robot without a flame, mark or state. */
extern "C" void RobotJet_construct(S_00619890 *p)
{
    p->a = -1;
    p->b = -1;
    p->c = -1;
    p->d = -1;
    p->e = -1;
}
