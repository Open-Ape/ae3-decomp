/* matching device: use -Os -G0 --param max-pending-list-length=4 to reproduce the instruction schedule. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));
typedef signed char v16qi __attribute__((vector_size(16)));

/* matching device: share the packed low-half reduction between both tests. */
static inline bool compareLow(u128 v, u128 key, v16qi m)
{
    v2di bits = __builtin_mips5900_pand((v2di)v, (v2di)m);
    v4si t = __builtin_mips5900_pceqw((v4si)(__int128_t)bits, (v4si)key);
    s32 valid;
    /* matching device: reduce the packed comparison to a scalar flag. */
    __asm__("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(valid) : "r"(t));
    return valid;
}

/* matching device: schedule the second byte mask around the two argument stores. */
static inline bool masked(u128 v, u128 key, const s128 *copy)
{
    /* matching device: keep the byte mask in t6. */
    register v16qi m asm("t6");
    /* matching device: compare each key byte with the zero register. */
    __asm__("pceqb %0,%1,$0" : "=r"(m) : "r"(key));
    /* matching device: expand nonzero key bytes into the mask. */
    __asm__("pceqb %0,%1,$0" : "=r"(m) : "r"(m), "m"(copy[0]));
    /* matching device: complete the high copy before applying the mask. */
    __asm__("" : "+r"(m) : "m"(copy[1]) : "memory");
    return compareLow(v, key, m);
}

/* Two aligned halves and zero-byte wildcards follow the packed key comparison. */
struct Name {
    s128 q[2];
    Name() {}
    /* matching device: copy the high half first for the by-value argument. */
    Name(const Name &o) { q[1] = o.q[1]; q[0] = o.q[0]; }
};
extern "C" s32 simd_matchesPattern(s128, s128);
extern "C" Name D_006DE010, D_006DE030;

/* matching device: pass the second pattern by value to allocate its own copy. */
static inline bool matches(const Name *value, Name key)
{
    /* matching device: keep the second half in the outgoing register. */
    register s128 hi asm("a1") = key.q[1];
    /* matching device: finish loading the high key before the second mask. */
    __asm__("" : "+r"(hi));
    return masked(value->q[0], key.q[0], key.q) && simd_matchesPattern(value->q[1], hi);
}

/* matching device: give the first copy a distinct lifetime in the caller. */
static inline bool initial(const Name *value, const Name &pattern, Name &copy)
{
    s128 key = pattern.q[0];
    /* matching device: retain the high half in a1 for the second comparison. */
    register s128 hi asm("a1") = pattern.q[1];
    s128 lo;
    /* matching device: load the aligned subject before expanding the byte mask. */
    asm("lq %0,0(%1)" : "=r"(lo) : "r"(value), "m"(value->q[0]));
    /* matching device: reuse t6 after the high key load. */
    register v16qi m asm("t6");
    /* matching device: identify zero bytes before copying the low key. */
    __asm__("pceqb %0,%1,$0" : "=r"(m) : "r"(key));
    /* matching device: interleave the low copy with the two byte comparisons. */
    asm("sq %1,%0" : "=m"(copy.q[0]) : "r"(key), "r"(m));
    /* matching device: expand the nonzero bytes after the low store. */
    __asm__("pceqb %0,%1,$0" : "=r"(m) : "r"(m), "m"(copy.q[0]));
    /* matching device: copy the high half once the mask is ready. */
    asm("sq %1,%0" : "=m"(copy.q[1]) : "r"(hi), "r"(m));
    /* matching device: use the completed copy before applying the mask. */
    asm("" : "+r"(m) : "m"(copy.q[1]));
    return compareLow(lo, key, m) && simd_matchesPattern(value->q[1], hi);
}

/* Whether the name of an area begins with "boss" or "specter"; the music of a costume is not played there. */
extern "C" bool music_isBossArea(const Name *value)
{
    Name copy;
    return initial(value, D_006DE010, copy) || matches(value, D_006DE030);
}
