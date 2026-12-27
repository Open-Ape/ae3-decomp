#include "common.h"
#include "name_compare.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

struct Name {
    u128 a, b;
    bool operator==(const Name &rhs) const {
        return sameName(a, rhs.a) && sameName(b, rhs.b);
    }
};

struct Owner {
    u8 pad[0x470];
    s32 flags;
};

/* matching device: compare each byte against the zero register */
static inline v4si zeroBytes(v4si value) {
    v4si result;
    asm("pceqb %0,%1,$0" : "=r"(result) : "r"(value));
    return result;
}

static inline s32 matches(u128 name, v4si input) {
    /* matching device: retain the pattern in t6 for comparison */
    register v4si pattern asm("$14") = input;
    v4si mask = zeroBytes(zeroBytes(pattern));
    v4si value = (v4si)__builtin_mips5900_pand((v2di)name, (v2di)mask);
    /* matching device: keep the filter result in t6 */
    register v4si eq asm("$14");
    /* matching device: word compare destination */
    asm("pceqw %0,%1,%2" : "=r"(eq) : "r"(value), "r"(pattern));
    /* matching device: reuse t6 for the scalar result */
    register s32 result asm("$14");
    /* matching device: reduce all four word comparisons */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

extern "C" {
extern v4si D_00711300, D_00711310;
extern char D_00711320[];
void *stage_getAreaName();
s32 presentStage_isTravelStation();
s32 gameMode_isTutorial();
s32 gameMode_isKnightTutorialStart();
s32 player_hasAnyCostume();
s32 gameMode_isFreePlay();
s32 gameMode_isTimeAttack();
Name Octaword_fromText(const char *);

void PlayerBody_readStageFlags(Owner *p) {
    s32 a = presentStage_isTravelStation();
    s32 b = gameMode_isTutorial();
    s32 c = gameMode_isKnightTutorialStart();
    Name current = *(Name *)stage_getAreaName();
    if (player_hasAnyCostume())
        p->flags |= 1;
    if ((!a && !b) || c)
        p->flags |= 2;
    if ((!a && !b) || c)
        p->flags |= 4;
    if (!b)
        p->flags |= 0x18;
    else
        p->flags |= 0x40;
    if (Octaword_fromText(D_00711320) == current)
        p->flags |= 0x20;
    if (matches(current.a, D_00711300) || matches(current.a, D_00711310))
        p->flags |= 0x80;
    if (gameMode_isFreePlay())
        p->flags |= 0x100;
    if (gameMode_isTimeAttack())
        p->flags |= 0x200;
}
}
