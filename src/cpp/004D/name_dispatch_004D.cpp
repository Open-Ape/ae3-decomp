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
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    u128 lo, hi;

    Name() {}

    /* matching device: keep a complete copy for each short-circuit operand. */
    Name(const Name &other) { *this = other; }

    bool operator==(const Name &b) const
    {
        return equalHalf(lo, b.lo) && equalHalf(hi, b.hi);
    }

    static bool matchWithDelayedFlag(u128 lo, const u128 &hi, const Name &b)
    {
        s32 first;
        u64 bits = packedEqual(lo, b.lo);
        /* matching device: start the result in the low comparison branch delay slot. */
        asm volatile("sltiu %0,%1,1" : "=r"(first) : "r"(~bits));
        bool result = false;
        if (first)
            result = equalHalf(hi, b.hi);
        return result;
    }

    bool empty() const
    {
        return equalHalf(lo, 0) && equalHalf(hi, 0);
    }
};

/* The dispatcher reads the name at +0xA0 and parses two suffixes within it. */
struct Dispatch {
    u8 pad[0xA0];
    Name key;

    bool exact(const Name &n) const
    {
        return equalHalf(key.lo, n.lo) && equalHalf(key.hi, n.hi);
    }

    bool matchesPattern(const Name &) const;
};

extern "C" {
extern const Name D_006DF740, D_006DF760, D_006DF780, D_006DF7A0;
extern const Name D_006DF7C0, D_006DF7E0, D_006DF800, D_006DF820;
extern const Name D_006DF840, D_006DF860;
s32 func_0044BDD8(u128, u128);
void *func_0029BB38(const Name *, s32);
void func_00203660();
#ifdef VERSION_SCPS_15096
void *func_001F30C4();
void *func_001188A0();
void *func_002FBCB8();
void *func_002EB4BC();
#else
s32 func_001F30C4();
void *func_00208BF4(s32);
s32 func_001188A0();
s32 func_002FBCB8();
s32 func_002EB4BC();
#endif
void *func_002BFD10();
void *func_002EB3C4();
void func_00208928();
s32 func_00236928();
void func_00271360();
void *func_0022E32C();
void Octaword_fromText(Name *, const char *);
void *func_0021AEC0(const Name &, s32, s32);
void *func_0022D2B4(Name *, s32);
void *func_00237FC0();
}

typedef long DoubleWords __attribute__((mode(V2DI)));
typedef signed char Bytes __attribute__((vector_size(16)));

/* matching device: expand each nonzero byte of the pattern into a mask. */
static inline s32 matchLow(u128 value, u128 pattern)
{
    Bytes mask;
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(pattern));
    /* matching device: invert the zero-byte mask against the zero register. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    DoubleWords masked = __builtin_mips5900_pand((DoubleWords)value, (DoubleWords)mask);
    Words bits;
    /* matching device: let the high half store precede the masked comparison. */
    asm("pceqw %0,%1,%2" : "=r"(bits) : "r"(masked), "r"(pattern));
    s32 result;
    /* matching device: reduce the packed mask with the inverted low doubleword. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

inline bool Dispatch::matchesPattern(const Name &pattern) const
{
    return matchLow(key.lo, pattern.lo) && func_0044BDD8(key.hi, pattern.hi);
}

extern "C" void *func_004D8BBC(Dispatch *self)
{
    Name key, value;
    Name *source = &self->key;
    if (self->matchesPattern(key = D_006DF740))
        return func_0029BB38(source, 0);

    func_00203660();
    if (Name::matchWithDelayedFlag(self->key.lo, self->key.hi, key = D_006DF760))
#ifdef VERSION_SCPS_15096
        return func_001F30C4();
    if (self->exact(key = D_006DF780))
        return func_001188A0();
    if (self->exact(key = D_006DF7A0))
        return func_002FBCB8();
    if (self->exact(key = D_006DF7C0))
        return func_002EB4BC();
#else
        return func_00208BF4(func_001F30C4());
    if (self->exact(key = D_006DF780))
        return func_00208BF4(func_001188A0());
    if (self->exact(key = D_006DF7A0))
        return func_00208BF4(func_002FBCB8());
    if (self->exact(key = D_006DF7C0))
        return func_00208BF4(func_002EB4BC());
#endif
    if (self->exact(key = D_006DF7E0))
        return func_002BFD10();
    if (self->exact(key = D_006DF800))
        return func_002EB3C4();
    if (self->exact(key = D_006DF820)) {
        func_00208928();
        if (func_00236928())
            func_00271360();
        return func_0022E32C();
    }

    if (self->matchesPattern(key = D_006DF840)) {
        Octaword_fromText(&value, (const char *)&self->key + 9);
        return func_0021AEC0(value, 1, 0);
    }
    if (self->matchesPattern(value = D_006DF860)) {
        Octaword_fromText(&key, (const char *)&self->key + 8);
        return func_0022D2B4(&key, 1);
    }
    return func_00237FC0();
}

/* The global message starts with a name. The handler supplies its owner at +4. */
struct Message {
    Name key;
};

extern "C" {
extern Message D_00772030;
extern s8 D_0072D3C8;
void func_004D6118(Name *);
}

static inline Message &current()
{
    if (!D_0072D3C8) {
        func_004D6118(&D_00772030.key);
        D_0072D3C8 = 1;
    }
    return D_00772030;
}

struct Handler {
    void *vtable;
    void *owner;
};

extern "C" {
extern const Name D_006DF8A0, D_006DF8C0, D_006DF8E0, D_006DF900;
extern const Name D_006DF920, D_006DF940, D_006DF960, D_006DF980;
extern const Name D_006DF9A0, D_006DF9C0, D_006DF9E0, D_006DFA00, D_006DFA20;
void *func_00207C44(void *);
void *func_00207CA0(void *, u8);
void *func_00207B4C(void *);
void *func_00207AFC(void *);
void *func_00207A78(void *);
void *func_00207BA4(void *);
void *func_00207A34(void *);
}

extern "C" void *func_004D9100(Handler *self)
{
    Name key = current().key;
    if (key.empty())
        return 0;
    if (key == Name(D_006DF8A0))
        return func_00207C44(self->owner);
    if (key == Name(D_006DF8C0))
        return func_00207CA0(self->owner, 1);
    if (key == Name(D_006DF8E0))
        return func_00207CA0(self->owner, 0);
    if (key == Name(D_006DF900))
        return func_00207B4C(self->owner);
    if (Name::matchWithDelayedFlag(key.lo, key.hi, Name(D_006DF920)))
        return func_00207AFC(self->owner);
    if (key == Name(D_006DF940))
        return func_00207A78(self->owner);
    if (key == Name(D_006DF960))
        return func_00207BA4(self->owner);
    if (key == Name(D_006DF980) || key == Name(D_006DF9A0) ||
        key == Name(D_006DF9C0) || key == Name(D_006DF9E0) ||
        key == Name(D_006DFA00) || key == Name(D_006DFA20)) {
        return func_00207A34(self->owner);
    }
    return 0;
}
