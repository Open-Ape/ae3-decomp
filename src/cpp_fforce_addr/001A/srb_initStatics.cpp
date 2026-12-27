/* matching device: -fforce-addr loads the address of each global into its own register. */
/* Static initialization of this unit's globals (the compiler's (initialize, priority) entry): 13 names,
 * one position, nine tables of name pairs and one object with a constructor and a destructor. Every pair is built in its own stack temporary and then copied.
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
#define FINALIZING (((priority ^ 0xFFFF) | init) == 0)

struct Registry;

extern "C" {
void Octaword_fromText(Name *name, const char *text);
void IpicStream_construct(Registry *registry);
void IpicStream_destruct(Registry *registry);

extern const char D_006D3D08[];
extern const char D_006D43D8[];
extern const char D_006D43E8[];
extern const char D_006D43F8[];
extern const char D_006D4408[];
extern const char D_006D4418[];
extern const char D_006D4428[];
extern const char D_006D4438[];
extern const char D_006D4448[];
extern const char D_006D4458[];
extern const char D_006D4470[];
extern const char D_006D4478[];
extern const char D_006D4490[];
extern const char D_006D44A0[];
extern const char D_006D44B0[];
extern const char D_006D44B8[];
extern const char D_006D44D0[];
extern const char D_006D44E8[];
extern const char D_006D4500[];
extern const char D_006D4518[];
extern const char D_006D4528[];
extern const char D_006D4540[];
extern const char D_006D4558[];
extern const char D_006D4570[];
extern const char D_006D4588[];
extern const char D_006D45A0[];
extern const char D_006D45B8[];
extern const char D_006D45D0[];
extern const char D_006D45E8[];
extern const char D_006D4600[];
extern const char D_006D4620[];
extern const char D_006D4640[];
extern const char D_006D4658[];
extern const char D_006D4668[];
extern const char D_006D4670[];
extern const char D_006D4688[];
extern const char D_006D4698[];
extern const char D_006D46A8[];
extern const char D_006D46B8[];
extern const char D_006D46D0[];
extern const char D_006D46E8[];
extern const char D_006D4700[];
extern const char D_006D4718[];
extern const char D_006D4730[];
extern const char D_006D4740[];

extern Vec4 D_00734250;
extern Registry D_0063F430;
extern Name D_00734130;
extern Name D_00734150;
extern Name D_00734170;
extern Name D_00734190;
extern Name D_007341B0;
extern Name D_007341D0;
extern Name D_007341F0;
extern Name D_00734210;
extern Name D_00734230;
extern Name D_00734760;
extern Name D_00734780;
extern Name D_007347A0;
extern Name D_007347C0;
extern NamePair D_00734260[1];
extern NamePair D_007342A0[2];
extern NamePair D_00734320[1];
extern NamePair D_00734360[3];
extern NamePair D_00734420[3];
extern NamePair D_007344E0[1];
extern NamePair D_00734520[7];
extern NamePair D_007346E0[1];
extern NamePair D_00734720[1];

void srb_initStatics(s32 init, s32 priority)
{
    NamePair pair0, pair1, pair2, pair3, pair4, pair5, pair6, pair7, pair8, pair9;
    NamePair pair10, pair11, pair12, pair13, pair14, pair15, pair16, pair17, pair18, pair19;

    if (INITIALIZING) {
        Octaword_fromText(&D_00734130, D_006D3D08);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734150, D_006D43D8);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734170, D_006D43E8);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734190, D_006D43F8);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_007341B0, D_006D4408);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_007341D0, D_006D4418);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_007341F0, D_006D4428);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734210, D_006D4438);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734230, D_006D4448);
    }
    if (INITIALIZING) {
        D_00734250.v = makeVec4(0.0f, 10000.0f, 0.0f, 1.0f);
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734260;

        BUILD_PAIR(pair0, D_006D4458, D_006D4470);
        *entry++ = pair0;
    }
    if (INITIALIZING) {
        NamePair *entry = D_007342A0;

        BUILD_PAIR(pair1, D_006D4478, D_006D4490);
        *entry++ = pair1;
        BUILD_PAIR(pair2, D_006D4458, D_006D44B0);
        *entry++ = pair2;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734320;

        BUILD_PAIR(pair3, D_006D44B8, D_006D44E8);
        *entry++ = pair3;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734360;

        BUILD_PAIR(pair4, D_006D4500, D_006D44A0);
        *entry++ = pair4;
        BUILD_PAIR(pair5, D_006D4528, D_006D4518);
        *entry++ = pair5;
        BUILD_PAIR(pair6, D_006D4540, D_006D44D0);
        *entry++ = pair6;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734420;

        BUILD_PAIR(pair7, D_006D4558, D_006D44A0);
        *entry++ = pair7;
        BUILD_PAIR(pair8, D_006D4570, D_006D4518);
        *entry++ = pair8;
        BUILD_PAIR(pair9, D_006D4588, D_006D44D0);
        *entry++ = pair9;
    }
    if (INITIALIZING) {
        NamePair *entry = D_007344E0;

        BUILD_PAIR(pair10, D_006D45B8, D_006D45D0);
        *entry++ = pair10;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734520;

        BUILD_PAIR(pair11, D_006D45E8, D_006D4600);
        *entry++ = pair11;
        BUILD_PAIR(pair12, D_006D45A0, D_006D4620);
        *entry++ = pair12;
        BUILD_PAIR(pair13, D_006D45A0, D_006D4640);
        *entry++ = pair13;
        BUILD_PAIR(pair14, D_006D45A0, D_006D4658);
        *entry++ = pair14;
        BUILD_PAIR(pair15, D_006D45A0, D_006D4668);
        *entry++ = pair15;
        BUILD_PAIR(pair16, D_006D4670, D_006D4688);
        *entry++ = pair16;
        BUILD_PAIR(pair17, D_006D4458, D_006D4698);
        *entry++ = pair17;
    }
    if (INITIALIZING) {
        NamePair *entry = D_007346E0;

        BUILD_PAIR(pair18, D_006D46A8, D_006D46B8);
        *entry++ = pair18;
    }
    if (INITIALIZING) {
        NamePair *entry = D_00734720;

        BUILD_PAIR(pair19, D_006D46D0, D_006D46E8);
        *entry++ = pair19;
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734760, D_006D4700);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_00734780, D_006D4718);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_007347A0, D_006D4730);
    }
    if (INITIALIZING) {
        Octaword_fromText(&D_007347C0, D_006D4740);
    }
    if (INITIALIZING) {
        IpicStream_construct(&D_0063F430);
    }
    if (FINALIZING) {
        IpicStream_destruct(&D_0063F430);
    }
}
}
