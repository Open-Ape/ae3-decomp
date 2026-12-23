#include "common.h"
#include "mmi.h"
#include "m2c_macros.h"

/* Layouts inferred from the two adjacent keys and the virtual calls. */
typedef struct { u128 lo, hi; } Key;
typedef struct Entry Entry;
struct Entry { void *(**vt)(Entry *, s128); };
typedef struct Source Source;
struct Source { f32 (**vt)(Source *); };
Entry *entities_find_0020B150(const Key *);
f32 func_0023CAE8(s32, s32);
void func_0038A460(void *, f32, f32);
extern s128 D_0071ACB0;

void func_005F7528(void *self)
{
    s32 empty = 0;
    s32 low = EQ128_ZERO(M2C_FIELD(self, s128 *, 0x240));
    const Key *first = self + 0x240;
    if (low)
        empty = EQ128_ZERO(M2C_FIELD(self, s128 *, 0x250)) != 0;

    void *left = NULL;
    if (!(empty & 0xFF)) {
        Entry *entry = entities_find_0020B150(first);
        if (entry)
            left = entry->vt[2](entry, D_0071ACB0);
    }
    if (left) {
        Source *source = *M2C_FIELD(self, Source ***, 0x400);
        func_0038A460(left, 0.0f, source->vt[6](source));
    }

    const Key *second = self + 0x260;
    s32 otherEmpty = 0;
    s32 otherLow = EQ128_ZERO(M2C_FIELD(self, s128 *, 0x260));
    if (otherLow)
        otherEmpty = EQ128_ZERO(M2C_FIELD(self, s128 *, 0x270)) != 0;

    /* matching device: preserve the second result across the handle call. */
    register void *right asm("s0") = NULL;
    if (!(otherEmpty & 0xFF)) {
        Entry *entry = entities_find_0020B150(second);
        if (entry)
            right = entry->vt[2](entry, D_0071ACB0);
    }
    if (right)
        func_0038A460(right, 0.0f, func_0023CAE8(M2C_FIELD(M2C_FIELD(self, void **, 0x2B0), s32 *, 0xFC), 0));
}
