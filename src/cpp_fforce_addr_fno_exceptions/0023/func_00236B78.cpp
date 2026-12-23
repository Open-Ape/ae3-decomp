/* matching device: -fforce-addr keeps the item loops indexed; -fno-exceptions lets the last register save fill the
 * first delay slot. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 equal(u128 a, u128 b)
{
    Halves lanes = __builtin_mips5900_ppach((Halves)(u128)0,
                                            (Halves)__builtin_mips5900_pceqw((Words)a, (Words)b));
    u128 packed = (u128)lanes;
    s64 difference = ~(s64)packed;
    s32 flag;
    /* matching device: keep the 0/1 flag as a value, so both tests of a name stay separate. */
    asm("sltiu %0,%1,1" : "=r"(flag) : "r"(difference));
    return flag;
}

struct Table;

struct Words128 {
    u128 lo, hi;
};

/* The copy constructor makes every argument a stack copy that lasts for the whole statement. */
struct Name : Words128 {
    Name() {}
    Name(const Name &n) : Words128(n) {}
};

static inline bool equals(const Name &a, const Name &b) { return equal(a.lo, b.lo) && equal(a.hi, b.hi); }
static inline bool differs(const Name &a, Name b) { return !equals(a, b); }

/* Inferred from the flag stores and the two item loops. */
struct Player {
    u8 pad0[0x1C];
    s32 skills[8];
    s32 items[12];
    u8 pad6C[0xC4 - 0x6C];
    s32 coins;
    u8 padC8[0x2D9 - 0xC8];
    u8 flag2D9, flag2DA;
    u8 pad2DB[0x38B - 0x2DB];
    u8 flag38B, flag38C, flag38D;
    u8 pad38E[0x406 - 0x38E];
    u8 flag406, flag407, flag408;
};

extern "C" {
Table *func_00271668();
Table *func_002716BC();
s32 func_003713F8(Table *, const Name &);
void func_00371424(Table *, const Name &, s32);
Name func_003714A0(Table *, const Name &);
void func_0026FB24(Player *, s32);
extern Player D_00649910;
extern const Name D_006E8DD0, D_006E8DF0, D_006E8E10, D_006E8E30, D_006E8E50, D_006E8E70, D_006E8E90;
extern const Name D_006E8EB0, D_006E8ED0, D_006E8EF0, D_006E8F10, D_006E8F30, D_006E8F50, D_006E8F70;
extern const Name D_006E8F90, D_006E8FB0, D_006E8FD0, D_006E8FF0, D_006E9010, D_006E9030, D_006E9050;
extern const Name D_006E9070, D_006E9090, D_006E90B0, D_006E90D0, D_006E90F0, D_006E9110, D_006E9130;
extern const Name D_006E9150;
}

static inline bool has(Table *table, Name key) { return (u8)func_003713F8(table, key); }
static inline void enable(Table *table, Name key)
{
    /* matching device: set the flag argument before the table argument. */
    register s32 enabled asm("a2") = 1;
    func_00371424(table, key, enabled);
}
static inline Name lookup(Table *table, Name key) { return func_003714A0(table, key); }

extern "C" void func_00236B78()
{
    Table *unlocks = func_00271668();
    Table *table = func_002716BC();
    Player *player = &D_00649910;
    if (has(unlocks, D_006E8DD0))
        enable(table, D_006E8DF0);
    if (has(unlocks, D_006E8E10))
        enable(table, D_006E8E30);
    if (has(unlocks, D_006E8E50))
        enable(table, D_006E8E70);
    if (has(unlocks, D_006E8E90))
        enable(table, D_006E8EB0);
    if (has(unlocks, D_006E8ED0))
        enable(table, D_006E8EF0);
    if (has(unlocks, D_006E8F10))
        enable(table, D_006E8F30);
    if (has(unlocks, D_006E8F50))
        enable(table, D_006E8F70);
    if (has(unlocks, D_006E8F90))
        enable(table, D_006E8FB0);
    if (has(unlocks, D_006E8FD0))
        player->flag38B = 1;
    if (has(unlocks, D_006E8FF0))
        player->flag38C = 1;
    if (has(unlocks, D_006E9010))
        player->flag38D = 1;
    if (has(unlocks, D_006E9030)) {
        player->flag406 = 1;
        enable(table, D_006E9050);
        enable(table, D_006E9070);
        player->flag2D9 = 1;
        player->flag2DA = 1;
    }
    if (has(unlocks, D_006E9090))
        player->flag408 = 1;
    if (has(unlocks, D_006E90B0))
        player->flag407 = 1;
#ifdef VERSION_SCPS_15096
    if (has(unlocks, D_006E9110)) {
        if (player->coins < 9999)
            func_0026FB24(player, 9999);
    }
#else
    if (differs(lookup(table, D_006E90D0), D_006E90F0)) {
        if (has(unlocks, D_006E9110)) {
            if (player->coins < 9999)
                func_0026FB24(player, 9999);
        }
    }
#endif
    if (has(unlocks, D_006E9130)) {
        for (s32 i = 0; i < 12; ++i)
            player->items[i] = 2;
    }
    if (has(unlocks, D_006E9150)) {
        for (s32 i = 0; i < 8; ++i)
            player->skills[i] = 2;
    }
}
