#include "common.h"
#include "m2c_macros.h"

/* The lookup copies two quadwords and compares each with the input key. */
typedef struct { s128 a, b; } Key;
typedef int Word4 __attribute__((vector_size(16)));

extern s32 func_0025C8D0(void *, u8);
extern s32 func_0025C9E0(void *, u8);
extern s32 *func_002716BC(void);
extern Key *func_003714A0(Key *, s32 *, void *);
extern const Key D_006E8C00;

static inline int equalHalf(u128 a, u128 b)
{
    Word4 eq = __builtin_mips5900_pceqw((Word4)a, (Word4)b);
    int result;
    /* matching device: reduce the four EE comparison lanes to a single flag. */
    __asm__("ppach %0, $0, %1\n\t"
            "nor %0, $0, %0\n\t"
            "sltiu %0, %0, 1"
            : "=r"(result) : "r"(eq));
    return result;
}

s32 func_00236414(void *entry)
{
    Key current, key;
    s32 start = func_0025C8D0(entry, 0);
    s32 *owner = func_002716BC();
    key = D_006E8C00;
    func_003714A0(&current, owner, &key);

    s32 same = 0;
    /* matching device: keep the clamp operand in t4 after the lookup. */
    register s32 zero asm("t4") = 0;
    /* matching device: use t7 for the input half and the comparison result. */
    register s128 low asm("t7") = ((Key *)entry)->a;
    s128 other = current.a;
    if (equalHalf(low, other)) {
        s128 high = current.b;
        same = equalHalf(((Key *)entry)->b, high) != 0;
    }
    if (same & 0xFF) {
        s32 delta = M2C_FIELD(entry, s32 *, 0x28) - start;
        s128 packed;
        s32 result;
        /* matching device: take the signed maximum per word and extract the low lane. */
        __asm__("pmaxw %0,%1,%2" : "=r"(packed) : "r"(delta), "r"(zero));
        /* matching device: sign-extend the low word of the packed result. */
        __asm__("sll %0,%1,0" : "=r"(result) : "r"(packed));
        return result;
    }
    return func_0025C9E0(entry, 0) - start;
}
