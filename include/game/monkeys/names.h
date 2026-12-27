#ifndef GAME_MONKEYS_NAMES_H
#define GAME_MONKEYS_NAMES_H

#include "game/entity.h"
#include "mmi.h"
#include "name_compare.h"

typedef s32 Words __attribute__((vector_size(16)));
typedef s16 Halfwords __attribute__((vector_size(16)));

/*
 * Names in the sources of the monkeys. Models, motions, sounds, effects and rows of tables are called by names of 32 bytes
 * (simd::Octaword), points of a model and parts of an object by names of 16 bytes. Both are compared as 128-bit integers.
 */

/* A name of up to 31 letters, written as a text: const NameText walk = {"ape_nrm_wlk_b"}; */
union NameText {
    char text[32];
    simd::Octaword name;

    operator const simd::Octaword &() const { return name; }
};

/* The same in the place where it is needed: monkeyJump_find(NAME("dive")). */
#define NAME(letters) copyOf(({ static const NameText constant = {letters}; &constant; }))
static inline simd::Octaword copyOf(const NameText *constant) { return constant->name; }

/* matching device: two words among the constants. The compare tool takes the zeros behind the last number or step of a function as
 * part of it; with these it stands at the end of a line of 16 bytes, as in the original. */
#define CONSTANT_FILLER \
    do { \
        static const s32 filler[2] = {0, 0}; \
        asm("" : : "i"(filler)); \
    } while (0)
#define CONSTANT_FILLER_WORD \
    do { \
        static const s32 filler = 0; \
        asm("" : : "i"(&filler)); \
    } while (0)

/* A name that gets its letters later. The constructor does nothing, but the compiler makes an empty loop for an array of them. */
struct LaterName : simd::Octaword {
    LaterName() {}
    void set(u128 first, const u128 &second)
    {
        u128 *halves = &lo;
        halves[0] = first;
        halves[1] = second;
    }
};

/* matching device: the compiler may not use the value that it has read before. */
static inline u128 readAgain(const volatile u128 &value) { return value; }

/* The empty name. */
static inline simd::Octaword noName()
{
    simd::Octaword none;
    none.lo = 0;
    none.hi = 0;
    return none;
}

/* Makes it the empty name. */
static inline const simd::Octaword &clearName(simd::Octaword &name)
{
    name.lo = 0;
    name.hi = 0;
    return name;
}

/* A name of up to 15 letters. */
union KeyText {
    char text[16];
    u128 key;

    operator u128() const { return key; }
};

/* 1 if two names of 16 bytes are equal, as EQ128. Here the caller gives the zero, which can stay in one register for more
 * than one comparison. */
static inline s32 sameKey(u128 a, u128 b, s128 zero)
{
    s128 equal;
    s32 result;
    asm("ppach %0,%1,%2" : "=r"(equal) : "r"(zero), "r"(__builtin_mips5900_pceqw((Words)a, (Words)b)));
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~(u64)equal));
    return result;
}

/* 1 if two long names are the same. */
static inline bool sameLongName(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameNameAsm4(a.lo, b.lo) && sameNameAsm4(a.hi, b.hi);
}

/* The end of a comparison: all words were equal. */
static inline s32 allEqual(Halfwords packed)
{
    s32 result;
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

/* The two halves of a name in a type of their own: the compiler may not move writes to them past other loads. */
union NameWords {
    struct {
        s128 lo, hi;
    };
    char text[32];
};

/* The comparison of two halves of names as the compiler builds it from its own functions for packed numbers. */
typedef s8 Bytes __attribute__((vector_size(16)));

static inline bool equalHalf(u128 a, u128 b)
{
    Words equal = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s128 packed = (s128)__builtin_mips5900_ppach((Halfwords)(s128)0, (Halfwords)equal);
    u64 bits = packed;
    u64 different = ~bits;
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

static inline bool equalFirstHalf(u128 a, u128 b)
{
    Words equal = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s128 packed = (s128)__builtin_mips5900_ppach((Halfwords)(s128)0, (Halfwords)equal);
    u64 bits = packed;
    s32 result;
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    /* matching device: gives the register free before the result is used. */
    asm volatile("" : "+r"(result));
    return result;
}

/* 0xFF for each byte that is 0. */
static inline u128 zeroBytes(u128 value)
{
    /* matching device: both comparisons use the register that is always 0. */
    register Bytes zero asm("$0");
    return (u128)__builtin_mips5900_pceqb((Bytes)value, zero);
}

/* The bytes of the pattern up to its end are the same in the value. */
static inline bool beginsLike(u128 value, u128 pattern)
{
    u128 mask = zeroBytes(zeroBytes(pattern));
    u128 head;
    Words equal;
    s32 result;
    /* matching device: in an asm statement these cost no time for the compiler, so it loads the pattern later. */
    asm("pand %0,%1,%2" : "=r"(head) : "r"(value), "r"(mask));
    asm("pceqw %0,%1,%2" : "=r"(equal) : "r"(head), "r"(pattern));
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

/* The name has no letters. The two halves come one by one, because the game often reads them from different pointers. */
static inline s32 isEmptyName(u128 lo, const u128 &hi)
{
    s32 empty = 0;
    if (EQ128_ZERO(lo))
        empty = EQ128_ZERO(hi) != 0;
    return empty;
}

extern "C" s32 simd_matchesPattern(u128 value, u128 pattern);     /* beginsLike as a function */

#endif
