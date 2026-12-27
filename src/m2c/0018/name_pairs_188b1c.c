#include "m2c_ee_packed.h"
extern s128 D_00732580;
typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct { Quad low, high; } Name;
typedef struct { Name first, second; } Pair;
extern int Octaword_fromText(Name *, const char *);
extern const char D_006D02A0[];
extern const char D_006D02D0[];
extern const char D_006D02B8[];
extern const char D_006D02E0[];
extern const char D_006D02F8[];
extern const char D_006D0308[];
extern const char D_006D0320[];
extern Pair D_00732590[];
extern Pair D_00732650[];

/* At startup, initializes a forward vector and four motion and option pairs for the elephant sequences in the rider
 * file. */
void rider_initStatics(int init, int priority)
{
    Name names[8];
    int skip = (priority ^ 65535) | (init ^ 1);

    if (!skip) {
        D_00732580 = m2c_ee_vec4_bits(0, 0, 1, 1);
        Pair *pairs0 = D_00732590;
        Pair *pairs1 = D_00732650;
        Octaword_fromText(&names[0], D_006D02A0);
        Octaword_fromText(&names[1], D_006D02D0);
        pairs0[0].first = names[0];
        D_00732590[0].second = names[1];
        Octaword_fromText(&names[2], D_006D02B8);
        Octaword_fromText(&names[3], D_006D02E0);
        pairs0[1].first = names[2];
        pairs0[1].second = names[3];
        Octaword_fromText(&names[4], D_006D02B8);
        Octaword_fromText(&names[5], D_006D02F8);
        pairs0[2].first = names[4];
        pairs0[2].second = names[5];
        Octaword_fromText(&names[6], D_006D0308);
        Octaword_fromText(&names[7], D_006D0320);
        pairs1[0].first = names[6];
        D_00732650[0].second = names[7];
        __asm__ volatile ("" ::: "memory");
    }
}
