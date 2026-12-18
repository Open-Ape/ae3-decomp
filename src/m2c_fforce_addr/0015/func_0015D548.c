#include "common.h"
#include "m2c_macros.h"

/* Inferred from the three pointers used by the resize and insertion routines. */
typedef struct { s32 *begin, *end, *limit; } Vector;

s32 func_0015DCDC(s32 ***, s32);
s32 func_0015DCF4(void **);
void func_0049B9E4(s32 *, s32 *, s32);
void func_0049BA4C(Vector *, s32 *, u32, const s32 *);
void *memmove(void *, const void *, u32);

void func_0015D548(void *self, s32 **source)
{
    /* matching device: keep the vector in s1 across the calls, with -fforce-addr for the input iterator. */
    register Vector *v asm("s1") = M2C_FIELD(self, Vector **, 0x48);
    s32 zero;
    u32 count, size;
    s32 i;
    s32 *end;

    func_0049B9E4(v->begin, v->end, 0);
    count = func_0015DCF4((void **)&source);
    end = v->end;
    size = end - v->begin;
    zero = 0;
    if (count < size) {
        s32 *start = v->begin + count;
        s32 removed;
        /* Erasing a suffix leaves an empty range to move. */
        memmove(start, end, 0);
        removed = (s32)((u8 *)end - (u8 *)start) >> 2;
        v->end -= removed;
    } else {
        func_0049BA4C(v, end, count - size, &zero);
    }

    if ((s32)count > 0) {
        s32 length = count;
        s32 ***input = &source;
        i = 0;

        do {
            s32 *slot = v->begin + i;
            s32 (***item)(void *) = (s32 (***)(void *))func_0015DCDC(input, i);
            *slot = (**item)(item);
        } while (++i < length);
    }
}
