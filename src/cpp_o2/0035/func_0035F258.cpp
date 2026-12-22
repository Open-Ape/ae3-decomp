/* matching device: -O2 places the quadword stores around the two compares. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* A 32-byte name held as two quadwords. */
struct Name {
    u128 lo;
    u128 hi;
};

/* matching device: the 128-bit compare of func_0036D6F4, written out in both halves. pceqw and ppach
 * give all ones in the low doubleword when the quadwords are equal. The first half inverts in asm and tests for
 * zero in C. The dead store to packed delays the if-conversion, which leaves sltiu before the branch. */
static inline s64 equalLow(u128 a, u128 b)
{
    v4si equal = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi halves = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)equal);
    __int128_t wide = (__int128_t)halves;
    u64 packed = wide;
    u64 inverted;
    __asm__("nor %0,$0,%1" : "=r"(inverted) : "r"(packed));
    s64 result = 0;
    if (inverted == 0) {
        result = 1;
        packed = 0;
    }
    return result;
}

/* matching device: the second half keeps nor and sltiu as two statements. */
static inline s32 equalHigh(u128 a, u128 b)
{
    v4si equal = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi halves = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)equal);
    __int128_t wide = (__int128_t)halves;
    u64 packed = wide;
    u64 inverted;
    s32 result;
    __asm__("nor %0,$0,%1" : "=r"(inverted) : "r"(packed));
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(inverted));
    return result;
}

static inline bool operator==(const Name &x, Name y)
{
    return equalLow(x.lo, y.lo) && equalHigh(x.hi, y.hi);
}

extern "C" {
/* "not_stop_sound_stream". matching device: declared as an array, which keeps its copy behind the compare. */
extern Name D_00713FA0[];
void func_0035EA90(void *);

/* Stops the object's sound stream unless the message says to keep it. */
void func_0035F258(void *self, Name message)
{
    if (!(message == D_00713FA0[0]))
        func_0035EA90(self);
}
}
