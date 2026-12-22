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

    bool empty() const { return equalHalf(lo, 0) && equalHalf(hi, 0); }
    bool operator!=(const Name &other) const { return !(*this == other); }

    bool operator==(const Name &other) const
    {
        return equalHalf(lo, other.lo) && equalHalf(hi, other.hi);
    }
};

/* The stage begins with a name and points to another at +0x20. */
struct Stage { Name key; Name *name; };
struct StageScreen { u8 pad[0x10]; Name key; };
struct State {
    s32 active;
    u8 pad04[0x20];
    s32 field24, field28;
    u8 pad2C[0x1C];
    s32 field48;
    u8 pad4C[0x1C];
    s32 field68;
    u8 pad6C[0x44];
    s32 fieldB0;
};

extern "C" {
extern const Name D_006E62D0, D_006E62F0, D_006E6310, D_006E6330;
extern const Name D_006E6350, D_006E6370, D_006E6390, D_006E63B0;
extern const Name D_006E63D0, D_006E63F0, D_006E6410, D_006E6430;
extern const Name D_006E6450, D_006E6470, D_006E6490, D_006E64B0;
extern const Name D_006E64D0, D_006E64F0, D_006E6510;
extern char D_006E6530[];
extern State D_00649910;
#ifdef VERSION_SCPS_15096
extern const Name D_JP_006C3C40, D_JP_006C3CC0, D_JP_006C3CE0, D_JP_006C3D00;
extern s32 D_006354CC;
#else
extern u8 D_00647930;
#endif
void *func_002716BC();
void func_00270DA8();
Stage *func_00290E3C(const Name *);
Name *func_003714A0(Name *, void *, const Name &);
void func_0026FAE8(State *, s32, s32);
Stage *func_00291014(const Name *);
void func_003714F4(void *, const Name &, const Name &);
void *func_0029BFA8(const Name *);
s32 func_003713F8(void *, const Name &);
s32 func_0023758C();
void *func_0020C2F4(Name *, s32);
void *func_00221CF4(const char *);
s32 func_0044BDD8(u128, u128);
void *func_0022051C(Name *, s32);
void *func_0021AEC0(const Name &, s32, s32);
Name *func_0022D278(Name *, const Name *);
void *func_0022D2B4(Name *, s32);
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
    u64 bits = packedEqual((u128)masked, pattern);
    s32 result;
    /* matching device: reduce the packed mask with the inverted low doubleword. */
    asm("not %0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

static inline bool matches(const Name &name, const Name &pattern)
{
    return matchLow(name.lo, pattern.lo) && func_0044BDD8(name.hi, pattern.hi);
}

/* matching device: retain the low-byte flag inversion before testing it. */
static inline bool unset(void *table, const Name &name)
{
    return (u8)func_003713F8(table, name) ^ 1;
}

/* matching device: interleave each quadword load with its store. */
static inline void copyName(volatile Name &dest, const volatile Name &src)
{
    dest.lo = src.lo;
    dest.hi = src.hi;
}

#ifdef VERSION_SCPS_15096
/* One more slot for temporary names: the early names and the names of the places share it. */
#define EARLY_NAME extra
#define PLACE_NAME extra
static inline bool IsModeOne() { return D_006354CC == 1; }
#else
#define EARLY_NAME last
#define PLACE_NAME target
#endif

extern "C" void *func_004EE6B8(StageScreen *self)
{
#ifdef VERSION_SCPS_15096
    Name current, key, target, value, result, extra, last;
#else
    Name current, key, target, value, result, last;
#endif
    void *table = func_002716BC();
    func_00270DA8();
    Stage *stage = func_00290E3C(&self->key);
    void *source = func_002716BC();
    func_003714A0(&current, source, key = D_006E62D0);
    if (current == (key = D_006E62F0)) {
        func_0026FAE8(&D_00649910, 1, 9);
        func_0026FAE8(&D_00649910, 2, 9);
        Stage *next = func_00291014(&self->key);
        target = D_006E6310;
        if (next) {
            copyName(value, next->key);
        } else {
            value.hi = value.lo = 0;
        }
        func_003714F4(table, target, value);
        if (next) {
            copyName(result, next->key);
        } else {
            result = D_006E6330;
        }
        return func_0029BFA8(&result);
    }
    if (stage->key != current) {
        if (unset(table, target = D_006E6350) && func_0023758C()) {
            key = D_006E6370;
            EARLY_NAME = D_006E6390;
            func_003714F4(table, key, EARLY_NAME);
        }
        EARLY_NAME = D_006E63B0;
        return func_0020C2F4(&EARLY_NAME, 0);
    }

    Stage *next = func_00291014(&current);
#ifdef VERSION_SCPS_15096
    if (IsModeOne()) {
        State *state = &D_00649910;
        s32 type = func_003713F8(table, EARLY_NAME = D_JP_006C3C40);
        if (!(stage->key == (EARLY_NAME = D_006E63D0))) {
            if (stage->key == (target = D_006E63F0)) {
                state->field48 = 2;
            } else if (stage->key == (key = D_006E6410)) {
                state->field68 = 2;
                if (type == 1) {
                    next = func_00290E3C(&(last = D_JP_006C3CC0));
                    state->field24 = 2;
                } else if (type == 2) {
                    next = func_00290E3C(&(last = D_JP_006C3CE0));
                    state->field24 = 2;
                    state->field28 = 2;
                }
            } else if (type != 3 || stage->key == (last = D_JP_006C3D00)) {
                return func_00221CF4(D_006E6530);
            }
        }
    }
#else
    if (D_00647930) {
        State *state = &D_00649910;
        if (!(stage->key == (last = D_006E63D0))) {
            if (stage->key == (target = D_006E63F0))
                state->field48 = 2;
            else if (stage->key == (key = D_006E6410))
                state->field68 = 2;
            else
                return func_00221CF4(D_006E6530);
        }
    }
#endif
    source = func_002716BC();
    func_003714F4(source, last = D_006E6430, next->key);
    func_003714F4(table, last = D_006E6450, next->key);
    if (matches(next->key, last = D_006E6470))
        return func_0022051C(next->name, 0);
    if (stage->key == (last = D_006E6490))
        return func_0021AEC0(PLACE_NAME = D_006E64B0, 0, 0);
    if (stage->key == (last = D_006E64D0))
        return func_0021AEC0(PLACE_NAME = D_006E64F0, 0, 0);
    func_0022D278(&last, &stage->key);
    if (!last.empty())
        return func_0022D2B4(&last, 0);
    PLACE_NAME = D_006E6510;
    return func_0020C2F4(&PLACE_NAME, 0);
}
