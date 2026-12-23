/* Creates the manager of a named boss. The name plus "Manager" is passed on as its key. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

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

struct Name {
    u128 lo, hi;

    Name() {}
    /* matching device: copying by assignment gives the retail load and store order. */
    Name(const Name &other) { *this = other; }

    bool operator==(const Name &b) const
    {
        return equalHalf(lo, b.lo) && equalHalf(hi, b.hi);
    }

    /* matching device: the first test clears its result in the branch delay slot. */
    bool equalsLateClear(const Name &b) const
    {
        s32 first = equalHalf(lo, b.lo);
        bool same = false;
        if (first)
            same = equalHalf(hi, b.hi);
        return same;
    }
};

struct Boss;

extern "C" {
extern const Name D_006BCA80, D_006BCAA0, D_006BCAC0, D_006BCAE0, D_006BCB00;
extern const Name D_006BCB20, D_006BCB40, D_006BCB60, D_006BCB80;
extern const char D_006BCBA0[];
s32 sprintf(char *, const char *, ...);
Name Octaword_fromText(const char *);
Boss *boss_Manager_006A5378_create(const Name &);
Boss *boss_Manager_006A49C0_create(const Name &);
Boss *boss_Manager_006A44A8_create(const Name &);
Boss *boss_Manager_006A2ED0_create(const Name &);
Boss *boss_Manager_006A56A8_create(const Name &);
Boss *boss_Manager_006A4CF8_create(const Name &);
Boss *boss_Manager_006A3DA8_create(const Name &);
Boss *boss_Manager_006A4068_create(const Name &);
Boss *boss_Manager_006A51D0_create(const Name &);

Boss *func_001116B8(const Name &name)
{
    char text[32];
    sprintf(text, D_006BCBA0, &name);
    Name key = Octaword_fromText(text);

    Name white = D_006BCA80;
    if (name.equalsLateClear(white))
        return boss_Manager_006A5378_create(key);
    Name red = D_006BCAA0;
    if (name == red)
        return boss_Manager_006A49C0_create(key);
    Name pink = D_006BCAC0;
    if (name == pink)
        return boss_Manager_006A44A8_create(key);
    Name blue = D_006BCAE0;
    if (name == blue)
        return boss_Manager_006A2ED0_create(key);
    Name yellow = D_006BCB00;
    if (name == yellow)
        return boss_Manager_006A56A8_create(key);
    Name specter = D_006BCB20;
    if (name == specter)
        return boss_Manager_006A4CF8_create(key);
    Name goliac = D_006BCB40;
    if (name == goliac)
        return boss_Manager_006A3DA8_create(key);
    Name goliac2 = D_006BCB60;
    if (name == goliac2)
        return boss_Manager_006A4068_create(key);
    Name tomouki = D_006BCB80;
    if (name == tomouki)
        return boss_Manager_006A51D0_create(key);
    return 0;
}
}
