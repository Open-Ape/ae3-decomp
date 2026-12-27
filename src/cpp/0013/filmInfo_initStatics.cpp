/* Static initialization of this unit's globals (the compiler's (initialize, priority) entry): a table of 22 32-byte
 * names copied from constants and one word. Names are inferred. */
#include "common.h"

union Quad {
    u128 bits;
    char text[16];
};

/* matching device: the copy reads plain quadwords and writes union members. The two alias sets give the retail order. */
struct Name {
    Quad part[2];
    void operator=(const Name &other)
    {
        const u128 *source = (const u128 *)&other;
        part[0].bits = source[0];
        part[1].bits = source[1];
    }
};

extern "C" {
extern Name D_0072F700[22];
extern s32 D_006326A8;
extern const Name D_006C7BF0;
extern const Name D_006C7C10;
extern const Name D_006C7C30;
extern const Name D_006C7C50;
extern const Name D_006C7C70;
extern const Name D_006C7C90;
extern const Name D_006C7CB0;
extern const Name D_006C7CD0;
extern const Name D_006C7CF0;
extern const Name D_006C7D10;
extern const Name D_006C7D30;
extern const Name D_006C7D50;
extern const Name D_006C7D70;
extern const Name D_006C7D90;
extern const Name D_006C7DB0;
extern const Name D_006C7DD0;
extern const Name D_006C7DF0;
extern const Name D_006C7E10;
extern const Name D_006C7E30;
extern const Name D_006C7E50;
extern const Name D_006C7E70;
extern const Name D_006C7E90;

void filmInfo_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Name *names = D_0072F700;

        names[0] = D_006C7BF0;
        names[1] = D_006C7C10;
        names[2] = D_006C7C30;
        names[3] = D_006C7C50;
        names[4] = D_006C7C70;
        names[5] = D_006C7C90;
        names[6] = D_006C7CB0;
        names[7] = D_006C7CD0;
        names[8] = D_006C7CF0;
        names[9] = D_006C7D10;
        names[10] = D_006C7D30;
        names[11] = D_006C7D50;
        names[12] = D_006C7D70;
        names[13] = D_006C7D90;
        names[14] = D_006C7DB0;
        names[15] = D_006C7DD0;
        names[16] = D_006C7DF0;
        names[17] = D_006C7E10;
        names[18] = D_006C7E30;
        names[19] = D_006C7E50;
        names[20] = D_006C7E70;
        names[21] = D_006C7E90;
    }
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        D_006326A8 = 0;
    }
}
}
