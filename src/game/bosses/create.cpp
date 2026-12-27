/*
 * Makes the manager of a boss by the name of the boss. The script of a stage creates a boss with this name; what it gets is a
 * boss_ManagerCreator (manager.h), which calls boss_createManager in its first update.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_base.h"
#include "game/bosses/manager.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Whether two halves of a name are the same: 1 or 0. */
static inline s32 equalHalf(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 same;
    /* matching device: test the inverted 64-bit mask; volatile keeps it ahead of the flag clear below. */
    asm volatile("sltiu %0,%1,1" : "=r"(same) : "r"(~bits));
    return same;
}

/* simd::Octaword with the comparison. */
struct BossName {
    u128 lo, hi;

    BossName() {}
    /* matching device: copying by assignment gives the retail load and store order. */
    BossName(const BossName &other) { *this = other; }

    bool operator==(const BossName &b) const
    {
        return equalHalf(lo, b.lo) && equalHalf(hi, b.hi);
    }

    /* matching device: the first test clears its result in the branch delay slot. */
    bool equalsLateClear(const BossName &b) const
    {
        s32 first = equalHalf(lo, b.lo);
        bool same = false;
        if (first)
            same = equalHalf(hi, b.hi);
        return same;
    }
};

extern "C" {
extern u8 boss_monkeyPartHidden;
extern const BossName D_006BCA80;       /* "white" */
extern const BossName D_006BCAA0;       /* "red" */
extern const BossName D_006BCAC0;       /* "pink" */
extern const BossName D_006BCAE0;       /* "blue" */
extern const BossName D_006BCB00;       /* "yellow" */
extern const BossName D_006BCB20;       /* "specter" */
extern const BossName D_006BCB40;       /* "goliac" */
extern const BossName D_006BCB60;       /* "goliac2" */
extern const BossName D_006BCB80;       /* "tomouki" */
s32 sprintf(char *, const char *, ...);
BossName Octaword_fromText(const char *);
void Entity_kill(Entity *self);
boss_Manager *boss_ManagerWhite_create(const BossName &);
boss_Manager *boss_ManagerRed_create(const BossName &);
boss_Manager *boss_ManagerPink_create(const BossName &);
boss_Manager *boss_ManagerBlue_create(const BossName &);
boss_Manager *boss_ManagerYellow_create(const BossName &);
boss_Manager *boss_ManagerSpecter_create(const BossName &);
boss_Manager *boss_ManagerGoliac_create(const BossName &);
boss_Manager *boss_ManagerGoliac2_create(const BossName &);
boss_Manager *boss_ManagerTomouki_create(const BossName &);

/* The manager is called like the boss, with "Manager" behind it. */
boss_Manager *boss_createManager(const simd::Octaword &boss)
{
    const BossName &name = (const BossName &)boss;
    char text[32];
    sprintf(text, "%sManager", &name);
    BossName managerName = Octaword_fromText(text);

    BossName white = D_006BCA80;
    if (name.equalsLateClear(white))
        return boss_ManagerWhite_create(managerName);
    BossName red = D_006BCAA0;
    if (name == red)
        return boss_ManagerRed_create(managerName);
    BossName pink = D_006BCAC0;
    if (name == pink)
        return boss_ManagerPink_create(managerName);
    BossName blue = D_006BCAE0;
    if (name == blue)
        return boss_ManagerBlue_create(managerName);
    BossName yellow = D_006BCB00;
    if (name == yellow)
        return boss_ManagerYellow_create(managerName);
    BossName specter = D_006BCB20;
    if (name == specter)
        return boss_ManagerSpecter_create(managerName);
    BossName goliac = D_006BCB40;
    if (name == goliac)
        return boss_ManagerGoliac_create(managerName);
    BossName goliac2 = D_006BCB60;
    if (name == goliac2)
        return boss_ManagerGoliac2_create(managerName);
    BossName tomouki = D_006BCB80;
    if (name == tomouki)
        return boss_ManagerTomouki_create(managerName);
    return 0;
}

inline boss_ManagerCreator::boss_ManagerCreator(simd::Octaword name) : Entity(BOSS_BASE_TAG, 0x80, name, ENTITY_BOSS), boss(name)
{
}

/* Called when the script of a stage creates a boss. From here on the bosses answer to query("monkey"). */
s32 boss_ManagerCreator_create(const simd::Octaword *boss)
{
    boss_monkeyPartHidden = false;
    new boss_ManagerCreator(*boss);
    return 0;
}

void boss_ManagerCreator::update()
{
    boss_createManager(boss);
    Entity_kill(this);
}

}
