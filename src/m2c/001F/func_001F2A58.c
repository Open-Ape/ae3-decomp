#include "common.h"

extern char D_006DC820[];
void _ZSt20__throw_out_of_rangePKc(const char *);
void func_004CFDB4(s8 *, s8 *, s32);
void func_00626C88(s8 **);
void func_00626EF0(s8 **);

/* The string layout follows the length and reference count reads before the data pointer. */
/* matching device: inline the header lookup and each checked byte access. */
static inline u32 length(s8 **s) { return ((u32 *)*s)[-3]; }

static inline s8 at(s8 **s, u32 i)
{
    if (i >= length(s))
        _ZSt20__throw_out_of_rangePKc(D_006DC820);
    func_00626C88(s);
    return (*s)[i];
}

s32 func_001F2A58(s8 **s)
{
    u32 result = 0;
    u32 i;
    u32 place = 1;

    if (((s32 *)*s)[-1] >= 0)
        func_00626EF0(s);
    s8 *first = *s;
    if (((s32 *)first)[-1] >= 0)
        func_00626EF0(s);
    func_004CFDB4(first, *s + length(s), 0);

    for (i = 0; i < length(s); ++i) {
        if (at(s, i) >= '0' && at(s, i) <= '9') {
            result += place * (at(s, i) - '0');
            place *= 10;
        }
    }
    return result;
}
