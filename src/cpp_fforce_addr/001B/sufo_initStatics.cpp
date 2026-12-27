/* matching device: -fforce-addr loads the address of each global into its own register. */
/* Static initialization of this unit's globals (the compiler's (initialize, priority) entry): seven corner vectors,
 * 13 names, one position and ten tables of name pairs. Every pair is built in its own stack temporary and then copied.
 * Names are inferred. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Vec4 {
    v4si v;
};

static inline v4si makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy, zw;
    /* matching device: pack the two float components into the low words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Quad {
    u128 bits;
};

struct Name {
    Quad lo, hi;
};

struct NamePair {
    Name first, second;
};

/* matching device: when the compiler fills a braced temporary it first notes that the old contents are dead. The note
 * is no instruction, but it takes a place in the schedule. Building an object of size zero gives the same note. */
struct Nothing {
    s32 none[0];
};
inline void *operator new(__SIZE_TYPE__, void *place)
{
    return place;
}
#define OLD_CONTENTS_DEAD() new (__builtin_frame_address(0)) Nothing()

#define BUILD_PAIR(pair, a, b)     \
    OLD_CONTENTS_DEAD();           \
    Octaword_fromText(&pair.first, a); \
    Octaword_fromText(&pair.second, b)

#define INITIALIZING (((priority ^ 0xFFFF) | (init ^ 1)) == 0)

extern "C" {
void Octaword_fromText(Name *name, const char *text);

extern const char D_006D4DD0[];
extern const char D_006D4DE0[];
extern const char D_006D4DF0[];
extern const char D_006D4E00[];
extern const char D_006D4E10[];
extern const char D_006D4E20[];
extern const char D_006D4E38[];
extern const char D_006D4E48[];
extern const char D_006D4E58[];
extern const char D_006D4E68[];
extern const char D_006D4E80[];
extern const char D_006D4E98[];
extern const char D_006D4EB0[];
extern const char D_006D4EC8[];
extern const char D_006D4ED8[];
extern const char D_006D4EF0[];
extern const char D_006D4F00[];
extern const char D_006D4F10[];
extern const char D_006D4F28[];
extern const char D_006D4F40[];
extern const char D_006D4F58[];
extern const char D_006D4F70[];
extern const char D_006D4F80[];
extern const char D_006D4F98[];
extern const char D_006D4FB0[];
extern const char D_006D4FC8[];
extern const char D_006D4FD8[];
extern const char D_006D4FF8[];
extern const char D_006D5010[];
extern const char D_006D5028[];
extern const char D_006D5040[];
extern const char D_006D5058[];
extern const char D_006D5068[];

extern Vec4 D_00734A20[7];
extern Vec4 D_00734BF0;
extern Name D_00734A90;
extern Name D_00734AB0;
extern Name D_00734AD0;
extern Name D_00734AF0;
extern Name D_00734B10;
extern Name D_00734B30;
extern Name D_00734B50;
extern Name D_00734B70;
extern Name D_00734B90;
extern Name D_00734BB0;
extern Name D_00734BD0;
extern Name D_00734F80;
extern Name D_00734FA0;
extern NamePair D_00734C00[1];
extern NamePair D_00734C40[2];
extern NamePair D_00734CC0[1];
extern NamePair D_00734D00[2];
extern NamePair D_00734D80[2];
extern NamePair D_00734E00[2];
extern NamePair D_00734E80[1];
extern NamePair D_00734EC0[1];
extern NamePair D_00734F00[1];
extern NamePair D_00734F40[1];

void sufo_initStatics(s32 init, s32 priority)
{
    NamePair pair0, pair1, pair2, pair3, pair4, pair5, pair6, pair7, pair8;
    NamePair pair9, pair10, pair11, pair12, pair13;

    if (INITIALIZING) {
        D_00734A20[0].v = makeVec4(1.0f, 0.0f, 0.0f, 0.0f);
        D_00734A20[1].v = makeVec4(0.0f, 1.0f, 0.0f, 0.0f);
        D_00734A20[2].v = makeVec4(1.0f, 1.0f, 0.0f, 0.0f);
        D_00734A20[3].v = makeVec4(0.0f, 0.0f, 1.0f, 0.0f);
        D_00734A20[4].v = makeVec4(1.0f, 0.0f, 1.0f, 0.0f);
        D_00734A20[5].v = makeVec4(0.0f, 1.0f, 1.0f, 0.0f);
        D_00734A20[6].v = makeVec4(1.0f, 1.0f, 1.0f, 0.0f);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734A90, D_006D4DD0);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734AB0, D_006D4DE0);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734AD0, D_006D4DF0);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734AF0, D_006D4E00);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734B10, D_006D4E10);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734B30, D_006D4E20);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734B50, D_006D4E38);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734B70, D_006D4E48);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734B90, D_006D4E58);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734BB0, D_006D4E68);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734BD0, D_006D4E80);
    }
    if (INITIALIZING) {
        D_00734BF0.v = makeVec4(0.0f, 10000.0f, 0.0f, 1.0f);
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734C00;

        BUILD_PAIR(pair0, D_006D4E98, D_006D4EC8);
        *entry++ = pair0;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734C40;

        BUILD_PAIR(pair1, D_006D4ED8, D_006D4EF0);
        *entry++ = pair1;
        BUILD_PAIR(pair2, D_006D4EB0, D_006D4F00);
        *entry++ = pair2;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734CC0;

        BUILD_PAIR(pair3, D_006D4EB0, D_006D4F28);
        *entry++ = pair3;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734D00;

        BUILD_PAIR(pair4, D_006D4F40, D_006D4F70);
        *entry++ = pair4;
        BUILD_PAIR(pair5, D_006D4F58, D_006D4F00);
        *entry++ = pair5;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734D80;

        BUILD_PAIR(pair6, D_006D4F80, D_006D4F98);
        *entry++ = pair6;
        BUILD_PAIR(pair7, D_006D4EB0, D_006D4F00);
        *entry++ = pair7;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734E00;

        BUILD_PAIR(pair8, D_006D4F10, D_006D4FB0);
        *entry++ = pair8;
        BUILD_PAIR(pair9, D_006D4F10, D_006D4FC8);
        *entry++ = pair9;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734E80;

        BUILD_PAIR(pair10, D_006D4F58, D_006D4FD8);
        *entry++ = pair10;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734EC0;

        BUILD_PAIR(pair11, D_006D4FF8, D_006D5010);
        *entry++ = pair11;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734F00;

        BUILD_PAIR(pair12, D_006D5028, D_006D5010);
        *entry++ = pair12;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734F40;

        BUILD_PAIR(pair13, D_006D5040, D_006D5010);
        *entry++ = pair13;
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734F80, D_006D5058);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734FA0, D_006D5068);
    }
}
}
