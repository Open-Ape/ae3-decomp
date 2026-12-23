/* matching device: -fno-schedule-insns and -fno-gcse keep the index
 * move in the branch delay slot after the packed zero test. */
#include "common.h"

typedef struct { u128 lo, hi; } Name;
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

/* Inferred from the position load and Y lane replacement. */
typedef struct {
    u8 pad[32];
    u128 pos;
    u8 pad30[44];
    f32 y;
} Body;

Name Octaword_fromText(const char *);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void func_00347F6C(s32 *, s32);

static inline s32 IsZero(u128 v)
{
    Words eq = __builtin_mips5900_pceqw((Words)v, (Words)(u128)0);
    typedef short Half __attribute__((vector_size(16)));
    Half packed = __builtin_mips5900_ppach((Half)(u128)0, (Half)eq);
    u128 bits = (u128)packed;
    u64 mask = bits;
    s32 result;
    /* matching device: reduce the four packed comparisons to one flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

void func_00349C1C(Body **self, const char *text, u128 pos, s32 index)
{
    Name key;
    s32 handle;
    s32 empty = IsZero(pos);
    /* matching device: defer saving the index until the comparison. */
    __asm__("" : "+r"(index));
    s32 saved = index;
    if (empty) {
        Body *p = *self;
        pos = SetY(p->pos, p->y);
    }
    Name *n = &key;
    *n = Octaword_fromText(text);
    handle = func_0036252C(n, (s128)pos, 64, 64, 1, 0, 0, 1.0f);
    func_00347F6C(&handle, saved);
}
