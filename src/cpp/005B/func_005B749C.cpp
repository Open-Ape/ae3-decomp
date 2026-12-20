#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline int Same(u128 a, u128 b)
{
    v4si c = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi h = __builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)c);
    int result;
    /* matching device: reduce the packed comparison to a single equality flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(h));
    return result;
}

/* The 32-byte stride and two packed comparisons suggest a name with two halves. */
struct Name {
    u128 a, b;
    bool operator==(const Name &rhs) const {
        return Same(a, rhs.a) && Same(b, rhs.b);
    }
};

static inline bool Matches(u128 first, const Name &name, const Name &key)
{
    return Same(first, key.a) && Same(name.b, key.b);
}

/* Search four names per iteration, then test the remaining names in order. */
extern "C" Name *func_005B749C(Name *p, Name *last, const Name &key)
{
    for (int count = (last - p) >> 2; count > 0; --count) {
        if (*p == key)
            return p;
        ++p;
        /* matching device: retain the previous element in t3 for the next load. */
        register Name *prev asm("t3") = p;
        /* matching device: finish the iterator copy before advancing p. */
        __asm__("" : "+r"(prev));
        if (*p == key)
            return p;
        ++p;
        int low = Same(prev[1].a, key.a);
        /* matching device: form the predecessor after the low comparison. */
        __asm__("" : "+r"(p) : "r"(low));
        prev = p;
        int match = 0;
        if (low)
            match = Same(p->b, key.b) != 0;
        if (match & 0xFF)
            return p;
        ++p;
        if (Matches(prev[1].a, *p, key))
            return p;
        ++p;
    }
    switch (last - p) {
    case 3:
        if (*p == key)
            return p;
        ++p;
        /* fall through */
    case 2:
        if (*p == key)
            return p;
        ++p;
        /* fall through */
    case 1:
        if (*p == key)
            return p;
        /* fall through */
    case 0:
        break;
    }
    return last;
}
