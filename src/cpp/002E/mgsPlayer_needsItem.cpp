#include "common.h"

struct State {
    u8 pad[0x1D6];
    s16 checks[3][3];
    u8 gap[0x70C - 0x1E8];
    s32 count;
};

extern State *D_00693D28;

static inline u8 Blocked(const s16 *p)
{
    u8 b;
    if (p[1] > 0 && p[0] <= 0)
        b = 0;
    else
        b = 1;
    /* matching device: test just the low byte of the combined flag. */
    asm("" : "+r"(b));
    return b;
}

/* Asked by hidden items: true if the ammunition of this kind (1 to 3) is used up or, for 4, health is below 3. */
extern "C" bool mgsPlayer_needsItem(s32 id)
{
    const State *p = D_00693D28;
    if (!p)
        return false;
    switch (id) {
    case 1:
        if (!Blocked(p->checks[0]))
            return true;
        break;
    case 2:
        if (!Blocked(p->checks[1]))
            return true;
        break;
    case 3:
        if (!Blocked(p->checks[2]))
            return true;
        break;
    case 4:
        if (p->count < 3)
            return true;
        break;
    }
    return false;
}
