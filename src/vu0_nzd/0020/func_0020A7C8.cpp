/* matching device: -mno-check-zero-division omits the trap on the value / limit ratio. */
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector scheduling. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Name { s128 lo, hi; };

/* One row of the drop table; every field is a list of relative weights. */
struct DropEntry {
    Name name;
    s32 specialCount[6];
    s32 specialWeight[5][6];
    s32 specialRate[5];
    s32 secondCount[5];
    s32 firstCount[5];
    s32 setWeight[5];
    s32 bonusWeight[4][3];
    s32 bonusCount[10];
    s32 bonusRate[4];
};

struct Status {
    u8 pad00[8];
    f32 level;
    u8 pad0C[8];
    f32 value;
    f32 limit;
};

struct ItemTally {
    s32 pad00[4];
    s32 bonus[4][3];
    s32 special[5][6];
    void addBonus(s32 row, s32 item) { bonus[row][item]++; }
    void addSpecial(s32 row, s32 item) { special[row][item]++; }
};
struct Tally {
    s32 set[1];
    ItemTally items;
};

struct Player { u8 pad00[0x30]; v4sf position; };

extern "C" {
extern Status D_00649910;
extern u8 D_00698E48[];
extern const char D_006DFFD0[], D_006DFFE8[], D_006DFFF8[];
extern s32 D_006E00F0[], D_006E0108[], D_006E01A0[], D_006E0300[];
s32 func_00207F84();
void *func_001C747C();
s32 func_00246F88(const char *, void *);
s32 func_00236878();
s32 snprintf(char *, u32, const char *, ...);
Name func_0035AB88(const char *);
DropEntry *func_001C7438(s32, const Name *);
DropEntry *func_001C7414(s32, s32);
Player *func_00221644();
s32 func_0020A718(s32 *, s32);
s32 func_0020A6D8(s32 *, s32, s32);
s32 func_002369B4();
s32 func_0036F508(void *, s32, s32);
void func_00207650(s32, s128, s128, s32, s32, s32, f32);
}

static inline s128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of lanes before joining them. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline v4sf direction(v4sf to, v4sf from)
{
    v4sf d = __builtin_mips5900_vsub(15, to, from, to);
    v4sf n;
    n = __builtin_mips5900_vmul(15, d, d, n);
    n = __builtin_mips5900_vaddbc(11, n, n, 2, n);
    n = __builtin_mips5900_vaddbc(15, n, n, 4, n);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, n, 1));
    d = __builtin_mips5900_vmulf(15, d, inv, d);
    return d;
}

static inline s32 amount(s32 kind, s32 most)
{
    s32 count;
    if (kind == 1)
        count = most;
    else
        count = func_0036F508(D_00698E48, 0, most) + 1;
    return count;
}

/* Rolls the drop table row for a level and spawns the items, or counts them in the tally. */
extern "C" void func_0020A7C8(s128 *position, s32 kind, s32 id, Tally *tally)
{
    if (func_00207F84())
        return;
    Status *status = &D_00649910;
    if ((u32)kind < 2) {
        /* matching device: one variable holds the table handle and later the drop set. */
        s32 set = func_00246F88(D_006DFFD0, func_001C747C());
        char text[32];
        snprintf(text, 32, func_00236878() ? D_006DFFE8 : D_006DFFF8, id);
        Name name = func_0035AB88(text);
        DropEntry *entry = func_001C7438(set, &name);
        if (!entry)
            entry = func_001C7414(set, 0);

        s128 dir = makeVec(0.0f, 0.0f, 1.0f, 1.0f);
        Player *player = func_00221644();
        if (player) {
            v4sf d = direction(*(v4sf *)position, player->position);
            dir = (s128)d;
        }

        set = func_0020A718(entry->setWeight, 5);
        if (tally) {
            tally->set[set]++;
        } else {
            s32 *first = entry->firstCount;
            s32 *second = entry->secondCount;
            if (first[set])
                func_00207650(0, *position, dir, D_006E00F0[set], amount(kind, first[set]), 0, 0.0f);
            if (second[set])
                func_00207650(0, *position, dir, D_006E0108[set], amount(kind, second[set]), 0, 0.0f);
        }

        if (func_002369B4()) {
            s32 row = func_0020A6D8(entry->bonusRate, 4, (s32)status->value * 5 / (s32)status->limit);
            if (row >= 0) {
                s32 item = func_0020A718(entry->bonusWeight[row], 3);
                if (tally) {
                    tally->items.addBonus(row, item);
                } else if (D_006E01A0[item] >= 0) {
                    s32 extra = D_006E01A0[item] == 10 ? func_0020A718(entry->bonusCount, 10) : 0;
                    func_00207650(0, *position, dir, D_006E01A0[item], extra + 1, 0, 0.0f);
                }
            }
        }

        s32 row = func_0020A6D8(entry->specialRate, 5, (s32)status->level - 1);
        if (row >= 0) {
            s32 item = func_0020A718(entry->specialWeight[row], 6);
            if (tally)
                tally->items.addSpecial(row, item);
            else if (D_006E0300[item] >= 0) {
                s32 *counts = entry->specialCount;
                func_00207650(0, *position, dir, D_006E0300[item], counts[item], 0, 0.0f);
            }
        }
    }
}
