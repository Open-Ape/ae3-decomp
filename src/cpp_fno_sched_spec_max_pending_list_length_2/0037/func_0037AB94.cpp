/* matching device: -fno-sched-spec and --param max-pending-list-length=2
 * keep the upper key store ahead of its packed comparison. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: reduce each four-word equality mask to one flag. */
template <bool separate>
static inline bool AllEqual(v4si mask)
{
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)mask);
    __int128_t wide = (__int128_t)packed;
    u64 bits = wide;
    s32 flag;
    if (separate) {
        /* matching device: keep the upper comparison mask in the branch delay slot. */
        asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=&r"(flag) : "r"(bits));
    } else {
        /* matching device: reuse the lower mask register for its result. */
        asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(bits));
    }
    return flag;
}

/* The copied key and method slot are inferred from the lookup and indirect call. */
struct Key { v4si a, b; };
struct Entry { u8 *(**vt)(Entry *, s128); };
extern "C" Entry *entities_find_0020B130(const Key *);
extern "C" s128 D_00719250;

extern "C" s32 func_0037AB94(const Key *src)
{
    Key key;
    /* matching device: retain the two key halves across the comparisons. */
    register const Key *copy asm("t7") = src;
    /* matching device: keep the copied key live across the comparison. */
    asm("" : "+r"(copy));
    v4si a = src->a;
    v4si b = copy->b;
    /* matching device: prepare the lookup argument before testing the key. */
    register Key *k asm("a0") = &key;

    key.a = a;
    key.b = b;

    v4si low = __builtin_mips5900_pceqw(a, (v4si)(__int128_t)0);
    /* matching device: hold the upper mask in t6 for the short-circuit test. */
    register v4si high asm("t6");
    /* matching device: schedule this comparison separately from the low half. */
    asm("pceqw %0,%1,$0" : "=r"(high) : "r"(b));
    s32 empty = AllEqual<false>(low) && AllEqual<true>(high);
    /* matching device: reuse t6 after the packed test. */
    register s32 result asm("t6") = 0;
    if (!(empty & 0xff)) {
        Entry *entry = entities_find_0020B130(k);
        result = 0;
        /* matching device: keep the zero result live at the null check. */
        asm("" : : "r"(result));
        if (entry) {
            u8 *p = entry->vt[2](entry, D_00719250);
            result = 0;
            if (p)
                result = p[4];
        }
    }
    return result;
}
