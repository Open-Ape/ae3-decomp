#include "demo_disc.h"
#include "name_compare.h"

struct Name {
    u128 lo, hi;

    bool operator==(const Name &other) const { return sameName(lo, other.lo) && sameName(hi, other.hi); }
    bool operator!=(const Name &other) const { return !(*this == other); }
};

/* A comment to play. The kind is always 2 here and its name stays empty. */
struct Request {
    s32 kind, id;
    Name name;
    Request(s32 id_) : kind(2), id(id_) { name.lo = 0; name.hi = 0; }
};

struct Table;
struct Demo;
struct Random;

struct StageComment {
    const char *stage;
    const char *flag;
    s32 id;
};

extern "C" {
extern s32 D_006499D4;
extern Random gameRandom;
extern const s8 D_00699CD8[];
extern void *StationTalk_vtable[];
extern const StageComment D_0071DD58[7];
extern const Name D_0071D640, D_0071D660;
extern const char D_0071D680[], D_0071D690[], D_0071D6A0[], D_0071D6B0[], D_0071D6B8[], D_0071D6C0[];
extern const char D_0071D6D8[], D_0071D6E0[], D_0071D6F8[], D_0071D700[], D_0071D718[], D_0071D720[];
extern const char D_0071D738[], D_0071D740[], D_0071D758[], D_0071D770[], D_0071D788[], D_0071D7A0[];
extern const char D_0071D7A8[], D_0071D7C8[], D_0071D7D0[], D_0071D7D8[], D_0071D7E0[], D_0071D7E8[];
int strcmp(const char *, const char *);
void *_Znwj(unsigned);
Name Octaword_fromText(const char *);
Name *stage_getAreaName();
Table *getGameValues();
Name Variables_getText(Table *, const Name &);
s32 Variables_getNumber(Table *, const Name &);
void Variables_setNumber(Table *, const Name &, s32);
s32 stage_countCaughtMonkeys(const Name &, s32);
Demo *TravelDemoManagerEntity_create(const Name &, const Request &);
s32 gameProgress_getItemPercent();
s32 gameProgress_hasEmptyStage();
s32 shop_hasVisitedAllParts();
s32 Random_int(Random *, s32, s32);
}

struct Comment {
    void **vtbl;
    Demo *demo;
    Comment(Demo *d) : demo(d) { vtbl = StationTalk_vtable; }
};

static inline bool isNew(Table *table, const Name &name) { return (u8)Variables_getNumber(table, name) ^ 1; }

static inline void markSeen(Table *table, const Name &name)
{
    /* matching device: load the table and flag arguments before the name. */
    register Table *to asm("a0") = table;
    register s32 value asm("a2") = 1;
    asm("" : : "r"(to), "r"(value));
    Variables_setNumber(to, name, value);
}

static inline void markSeenKeepName(Table *table, const Name &name)
{
    /* matching device: load the flag argument first and keep the name's address in use after the call. */
    register s32 value asm("a2") = 1;
    Variables_setNumber(table, name, value);
    asm("" : : "r"(&name));
}

static inline Comment *play(const Name &demo, s32 id)
{
    Demo *created = TravelDemoManagerEntity_create(demo, Request(id));
    return new Comment(created);
}

static inline Name lookup(Table *table, const Name &key) { return Variables_getText(table, key); }

/* Picks the next commentary for the stage being travelled to, or none. */
extern "C" Comment *stationTalk_choose()
{
    Name demo = Octaword_fromText(D_0071D680);
    if (*stage_getAreaName() != Octaword_fromText(D_0071D690))
        return 0;

    Name stage = Variables_getText(getGameValues(), Octaword_fromText(D_0071D6A0));
    Table *table = getGameValues();
    for (u32 i = 0; i < 7; i++) {
        if (isDemo() && D_0071DD58[i].id == 16)
            break;
        if (strcmp(D_0071DD58[i].stage, (const char *)&stage) == 0) {
            Name flag = Octaword_fromText(D_0071DD58[i].flag);
            if (!(u8)Variables_getNumber(table, flag)) {
                Demo *created = TravelDemoManagerEntity_create(demo, Request(D_0071DD58[i].id));
                Variables_setNumber(table, flag, 1);
                return new Comment(created);
            }
        }
    }

    if (stage == Octaword_fromText(D_0071D6B0)) {
        if (stage_countCaughtMonkeys(Octaword_fromText(D_0071D6B8), 0) > 0) {
            const char *flag = D_0071D6C0;
            if (isNew(table, Octaword_fromText(flag))) {
                markSeen(table, Octaword_fromText(flag));
                return play(demo, 5);
            }
        }
        if (stage_countCaughtMonkeys(Octaword_fromText(D_0071D6D8), 0) > 0) {
            const char *flag = D_0071D6E0;
            if (isNew(table, Octaword_fromText(flag))) {
                markSeen(table, Octaword_fromText(flag));
                return play(demo, 6);
            }
        }
        if (stage_countCaughtMonkeys(Octaword_fromText(D_0071D6F8), 0) > 0) {
            const char *flag = D_0071D700;
            if (isNew(table, Octaword_fromText(flag))) {
                markSeenKeepName(table, Octaword_fromText(flag));
                return play(demo, 7);
            }
        }
        if (stage_countCaughtMonkeys(Octaword_fromText(D_0071D718), 0) > 0) {
            const char *flag = D_0071D720;
            if (isNew(table, Octaword_fromText(flag))) {
                markSeen(table, Octaword_fromText(flag));
                return play(demo, 8);
            }
        }
        if (stage_countCaughtMonkeys(Octaword_fromText(D_0071D738), 0) > 0) {
            const char *flag = D_0071D740;
            if (isNew(table, Octaword_fromText(flag))) {
                /* matching device: count one more use of the flag pointer. */
                register const char *again asm("a1") = flag;
                asm("" : : "r"(again));
                markSeen(table, Octaword_fromText(again));
                return play(demo, 9);
            }
        }
        if (isNew(table, Octaword_fromText(D_0071D758))) {
            markSeen(table, Octaword_fromText(D_0071D758));
            return play(demo, 18);
        }
        const char *freePlay = D_0071D770;
        if (isNew(table, Octaword_fromText(freePlay))) {
            if (gameProgress_hasEmptyStage()) {
                markSeen(table, Octaword_fromText(freePlay));
                return play(demo, 17);
            }
        }
    }

    Name mecha = lookup(table, Octaword_fromText(D_0071D788));
    if (mecha == Octaword_fromText(D_0071D7A0)) {
        if (isNew(table, Octaword_fromText(D_0071D7A8))) {
            markSeen(table, Octaword_fromText(D_0071D7A8));
            return play(demo, 11);
        }
    } else if (mecha == Octaword_fromText(D_0071D7E0)) {
        if (isNew(table, Octaword_fromText(D_0071D7E8))) {
            markSeen(table, Octaword_fromText(D_0071D7E8));
            return play(demo, 12);
        }
    }

    if (stage == Octaword_fromText(D_0071D7C8))
        return 0;
    if (stage == Octaword_fromText(D_0071D7D0))
        return 0;
    if (stage == Octaword_fromText(D_0071D7D8))
        return 0;

    {
        Name unsaved = D_0071D640;
        if (Variables_getNumber(table, unsaved) > 10) {
            Name reset = D_0071D660;
            Variables_setNumber(table, reset, 0);
            return play(demo, 19);
        }
    }

    s32 clears = gameProgress_getItemPercent();
    s32 chance = clears < 10 ? 5 : 0;
    bool late = false;
    if (!shop_hasVisitedAllParts())
        chance = 10;
    if (stage == Octaword_fromText(D_0071D6B0) && clears < 30)
        late = true;
    if (late)
        chance = 10;
    if (D_006499D4 < 500)
        chance /= 2;
    if (chance > 0 && Random_int(&gameRandom, 0, 100) < chance)
        return play(demo, 20);
    if (stage != Octaword_fromText(D_0071D6B0)) {
        s32 pick = Random_int(&gameRandom, 0, 30);
        if (pick < 3)
            return play(demo, *(D_00699CD8 + pick));
    }
    return 0;
}
