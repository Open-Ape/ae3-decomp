#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Each name is compared as two groups of four words. */
static inline s32 equalHalf(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    u128 lo, hi;

    bool operator==(const Name &other) const { return equalHalf(lo, other.lo) && equalHalf(hi, other.hi); }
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
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
#else
extern u8 D_00647930;
#endif
extern s32 D_006499D4;
extern Random D_00698E48;
extern const s8 D_00699CD8[];
extern void *D_006B7108[];
extern const StageComment D_0071DD58[7];
extern const Name D_0071D640, D_0071D660;
extern const char D_0071D680[], D_0071D690[], D_0071D6A0[], D_0071D6B0[], D_0071D6B8[], D_0071D6C0[];
extern const char D_0071D6D8[], D_0071D6E0[], D_0071D6F8[], D_0071D700[], D_0071D718[], D_0071D720[];
extern const char D_0071D738[], D_0071D740[], D_0071D758[], D_0071D770[], D_0071D788[], D_0071D7A0[];
extern const char D_0071D7A8[], D_0071D7C8[], D_0071D7D0[], D_0071D7D8[], D_0071D7E0[], D_0071D7E8[];
int strcmp(const char *, const char *);
void *_Znwj(unsigned);
Name func_0035AB88(const char *);
Name *func_00207F78();
Table *func_002716BC();
Name func_003714A0(Table *, const Name &);
s32 func_003713F8(Table *, const Name &);
void func_00371424(Table *, const Name &, s32);
s32 func_0025C8D0(const Name &, s32);
Demo *func_00387CEC(const Name &, const Request &);
s32 func_00221C50();
s32 func_00236570();
s32 func_002375B8();
s32 func_0036F508(Random *, s32, s32);
}

struct Comment {
    void **vtbl;
    Demo *demo;
    Comment(Demo *d) : demo(d) { vtbl = D_006B7108; }
};

static inline bool isNew(Table *table, const Name &name) { return (u8)func_003713F8(table, name) ^ 1; }

static inline void markSeen(Table *table, const Name &name)
{
    /* matching device: load the table and flag arguments before the name. */
    register Table *to asm("a0") = table;
    register s32 value asm("a2") = 1;
    asm("" : : "r"(to), "r"(value));
    func_00371424(to, name, value);
}

static inline void markSeenKeepName(Table *table, const Name &name)
{
    /* matching device: load the flag argument first and keep the name's address in use after the call. */
    register s32 value asm("a2") = 1;
    func_00371424(table, name, value);
    asm("" : : "r"(&name));
}

static inline Comment *play(const Name &demo, s32 id)
{
    Demo *created = func_00387CEC(demo, Request(id));
    return new Comment(created);
}

static inline Name lookup(Table *table, const Name &key) { return func_003714A0(table, key); }

/* Picks the next commentary for the stage being travelled to, or none. */
#ifdef VERSION_SCPS_15096
static inline bool IsMode(s32 mode) { return D_006354CC == mode; }
#endif

extern "C" Comment *func_0038886C()
{
    Name demo = func_0035AB88(D_0071D680);
    if (*func_00207F78() != func_0035AB88(D_0071D690))
        return 0;

    Name stage = func_003714A0(func_002716BC(), func_0035AB88(D_0071D6A0));
    Table *table = func_002716BC();
    for (u32 i = 0; i < 7; i++) {
#ifdef VERSION_SCPS_15096
        if (IsMode(1) && D_0071DD58[i].id == 16)
#else
        if (D_00647930 && D_0071DD58[i].id == 16)
#endif
            break;
        if (strcmp(D_0071DD58[i].stage, (const char *)&stage) == 0) {
            Name flag = func_0035AB88(D_0071DD58[i].flag);
            if (!(u8)func_003713F8(table, flag)) {
                Demo *created = func_00387CEC(demo, Request(D_0071DD58[i].id));
                func_00371424(table, flag, 1);
                return new Comment(created);
            }
        }
    }

    if (stage == func_0035AB88(D_0071D6B0)) {
        if (func_0025C8D0(func_0035AB88(D_0071D6B8), 0) > 0) {
            const char *flag = D_0071D6C0;
            if (isNew(table, func_0035AB88(flag))) {
                markSeen(table, func_0035AB88(flag));
                return play(demo, 5);
            }
        }
        if (func_0025C8D0(func_0035AB88(D_0071D6D8), 0) > 0) {
            const char *flag = D_0071D6E0;
            if (isNew(table, func_0035AB88(flag))) {
                markSeen(table, func_0035AB88(flag));
                return play(demo, 6);
            }
        }
        if (func_0025C8D0(func_0035AB88(D_0071D6F8), 0) > 0) {
            const char *flag = D_0071D700;
            if (isNew(table, func_0035AB88(flag))) {
                markSeenKeepName(table, func_0035AB88(flag));
                return play(demo, 7);
            }
        }
        if (func_0025C8D0(func_0035AB88(D_0071D718), 0) > 0) {
            const char *flag = D_0071D720;
            if (isNew(table, func_0035AB88(flag))) {
                markSeen(table, func_0035AB88(flag));
                return play(demo, 8);
            }
        }
        if (func_0025C8D0(func_0035AB88(D_0071D738), 0) > 0) {
            const char *flag = D_0071D740;
            if (isNew(table, func_0035AB88(flag))) {
                /* matching device: count one more use of the flag pointer. */
                register const char *again asm("a1") = flag;
                asm("" : : "r"(again));
                markSeen(table, func_0035AB88(again));
                return play(demo, 9);
            }
        }
        if (isNew(table, func_0035AB88(D_0071D758))) {
            markSeen(table, func_0035AB88(D_0071D758));
            return play(demo, 18);
        }
        const char *freePlay = D_0071D770;
        if (isNew(table, func_0035AB88(freePlay))) {
            if (func_00236570()) {
                markSeen(table, func_0035AB88(freePlay));
                return play(demo, 17);
            }
        }
    }

    Name mecha = lookup(table, func_0035AB88(D_0071D788));
    if (mecha == func_0035AB88(D_0071D7A0)) {
        if (isNew(table, func_0035AB88(D_0071D7A8))) {
            markSeen(table, func_0035AB88(D_0071D7A8));
            return play(demo, 11);
        }
    } else if (mecha == func_0035AB88(D_0071D7E0)) {
        if (isNew(table, func_0035AB88(D_0071D7E8))) {
            markSeen(table, func_0035AB88(D_0071D7E8));
            return play(demo, 12);
        }
    }

    if (stage == func_0035AB88(D_0071D7C8))
        return 0;
    if (stage == func_0035AB88(D_0071D7D0))
        return 0;
    if (stage == func_0035AB88(D_0071D7D8))
        return 0;

    {
        Name unsaved = D_0071D640;
        if (func_003713F8(table, unsaved) > 10) {
            Name reset = D_0071D660;
            func_00371424(table, reset, 0);
            return play(demo, 19);
        }
    }

    s32 clears = func_00221C50();
    s32 chance = clears < 10 ? 5 : 0;
    bool late = false;
    if (!func_002375B8())
        chance = 10;
    if (stage == func_0035AB88(D_0071D6B0) && clears < 30)
        late = true;
    if (late)
        chance = 10;
    if (D_006499D4 < 500)
        chance /= 2;
    if (chance > 0 && func_0036F508(&D_00698E48, 0, 100) < chance)
        return play(demo, 20);
    if (stage != func_0035AB88(D_0071D6B0)) {
        s32 pick = func_0036F508(&D_00698E48, 0, 30);
        if (pick < 3)
            return play(demo, *(D_00699CD8 + pick));
    }
    return 0;
}
