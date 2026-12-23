#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: pack the four word comparisons into one doubleword. */
static inline u64 packedEqual(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    return full;
}

static inline s32 equalHalf(u128 a, u128 b)
{
    u64 bits = packedEqual(a, b);
    s32 result;
    /* matching device: test the inverted low doubleword. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

static inline s32 equalFirst(u128 a, u128 b)
{
    u64 bits = packedEqual(a, b);
    s32 result;
    /* matching device: defer the initial flag until the low-half test completes. */
    asm volatile("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    u128 lo, hi;
};

/* The two flag bytes follow the name tested by the dispatch branches. */
struct DispatchScreen {
    u8 pad[0x10];
    Name key;
    u8 flag30, flag31;

    /* matching device: initialize the flag in the first branch delay slot. */
    bool matchesDelayed(const Name &n) const
    {
        s32 first = equalFirst(key.lo, n.lo);
        bool result = false;
        if (first)
            result = equalHalf(key.hi, n.hi);
        return result;
    }

    bool matches(const Name &n) const
    {
        return equalHalf(key.lo, n.lo) && equalHalf(key.hi, n.hi);
    }

    /* The next two forms are for one place each in the later versions. The Japanese version has the plain test there,
       written out: a call of matches() from here gives other code. */
#ifdef VERSION_SCPS_15096
    bool matchesEarlyExit(const Name &n) const { return equalHalf(key.lo, n.lo) && equalHalf(key.hi, n.hi); }
    bool matchesInRegister(const Name &n) const { return equalHalf(key.lo, n.lo) && equalHalf(key.hi, n.hi); }
#else
    /* matching device: the early return starts a fresh low-half copy at the next test. */
    bool matchesEarlyExit(const Name &n) const
    {
        if (!equalHalf(key.lo, n.lo))
            return false;
        return equalHalf(key.hi, n.hi) != 0;
    }

    /* matching device: retain the comparison flag in t3 across the upper-half test. */
    bool matchesInRegister(const Name &n) const
    {
        register s32 result asm("t3") = 0;
        if (equalHalf(key.lo, n.lo)) {
            s32 high = equalHalf(key.hi, n.hi);
            result = high != 0;
            /* matching device: keep the high comparison separate from the flag. */
            asm("" : : "r"(high));
        }
        /* matching device: test the low byte in t7. */
        register s32 flag asm("t7") = (u8)result;
        return flag;
    }
#endif
};

extern "C" {
extern const Name D_006E3910, D_006E3930, D_006E3950, D_006E3970;
extern const Name D_006E3990, D_006E39B0, D_006E39D0, D_006E39F0;
extern const Name D_006E3A10, D_006E3A30, D_006E3A50, D_006E3A70;
extern const Name D_006E3A90, D_006E3AB0, D_006E3AD0, D_006E3AF0;
extern const Name D_006E3B10, D_006E3B30, D_006E3B50, D_006E3B70;
extern const Name D_006E3B90, D_006E3BB0, D_006E3BD0, D_006E3BF0;
extern const Name D_006E3C10, D_006E3C30, D_006E3C50, D_006E3C70;
extern const Name D_006E3C90, D_006E3CB0, D_006E3CD0, D_006E3CF0;
extern const Name D_006E3D10, D_006E3D30, D_006E3D50, D_006E3D70;
extern const Name D_006E3D90, D_006E3DB0, D_006E3DD0, D_006E3DF0;
extern const char D_006E3E10[];
void *func_002716BC();
void *func_0015958C();
Name *Octaword_fromText(Name *, const char *);
void *func_0029BB38(const Name *, s32);
void *func_0021AEC0(const Name &, s32, s32);
void *func_0022E32C();
void *func_002072A0();
void func_00237180();
void *func_0020C2F4(Name *, s32);
void func_003714F4(void *, const Name &, const Name &);
void *func_0022051C(Name *, s32);
void *func_0029BFA8(const Name *);
void func_002371B4();
void *func_002EB3C4();
}

/* matching device: form a single flag for the six alternatives. */
static inline bool inGroup(DispatchScreen *self, Name *slots)
{
    return self->matches(slots[1] = D_006E3970) || self->matches(slots[0] = D_006E3990) ||
           self->matches(slots[2] = D_006E39B0) || self->matches(slots[3] = D_006E39D0) ||
           self->matches(slots[4] = D_006E39F0) || self->matches(slots[5] = D_006E3A10);
}

static inline void setName(void *table, Name *slots, const Name &key, const Name &value)
{
    slots[4] = key;
    slots[3] = value;
    func_003714F4(table, slots[4], slots[3]);
}

extern "C" void *func_004E31C4(DispatchScreen *self)
{
    /* matching device: reuse the six name temporaries after the group test. */
    Name slots[6];
    void *table = func_002716BC();
    if (self->flag31)
        return func_0015958C();
    if (self->flag30) {
        Octaword_fromText(&slots[0], D_006E3E10);
        return func_0029BB38(&slots[0], 1);
    }
    if (self->matchesDelayed(slots[0] = D_006E3910))
        return func_0021AEC0(slots[1] = D_006E3930, 0, 0);
    if (self->matches(slots[1] = D_006E3950) || inGroup(self, slots) || self->matchesDelayed(slots[5] = D_006E3A30))
        return func_0022E32C();
#ifndef VERSION_SCPS_15096
    if (self->matches(slots[5] = D_006E3A50)) /* "demo_scene01" is new in the later versions */
        return func_0022E32C();
#endif
    if (self->matches(slots[5] = D_006E3A70))
        return func_002072A0();
    if (self->matches(slots[5] = D_006E3A90)) {
        func_00237180();
        slots[4] = D_006E3AB0;
        return func_0020C2F4(&slots[4], 0);
    }
    if (self->matchesEarlyExit(slots[5] = D_006E3AD0))
        return func_0021AEC0(slots[4] = D_006E3AF0, 0, 0);
    if (self->matchesInRegister(slots[5] = D_006E3B10)) {
        setName(table, slots, D_006E3B30, D_006E3B50);
        slots[4] = D_006E3B70;
        return func_0022051C(&slots[4], 0);
    }
    if (self->matches(slots[5] = D_006E3B90)) {
        setName(table, slots, D_006E3BB0, D_006E3BD0);
        slots[4] = D_006E3BF0;
        return func_0029BFA8(&slots[4]);
    }
    if (self->matches(slots[5] = D_006E3C10)) {
        setName(table, slots, D_006E3C30, D_006E3C50);
        slots[4] = D_006E3C70;
        return func_0022051C(&slots[4], 0);
    }
    if (self->matches(slots[5] = D_006E3C90))
        return func_0021AEC0(slots[4] = D_006E3CB0, 0, 0);
    if (self->matches(slots[5] = D_006E3CD0)) {
        func_002371B4();
        slots[4] = D_006E3CF0;
        return func_0029BFA8(&slots[4]);
    }
    if (self->matches(slots[5] = D_006E3D10))
        return func_0021AEC0(slots[4] = D_006E3D30, 0, 0);
    if (self->matches(slots[5] = D_006E3D50)) {
        setName(table, slots, D_006E3D70, D_006E3D90);
        slots[4] = D_006E3DB0;
        return func_0029BFA8(&slots[4]);
    }
    if (self->matches(slots[5] = D_006E3DD0))
        return func_002EB3C4();
    slots[5] = D_006E3DF0;
    return func_0020C2F4(&slots[5], 0);
}
