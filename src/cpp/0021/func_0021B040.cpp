// Constructor of a counted array of 16-byte entries (the entries have an empty constructor). Retail keeps both
// constructor copies: the base-object one (C2) at 0x0021B040 and the complete-object one (C1) at 0x0021B0B0.
#include "common.h"

struct Entry_0021B040 {
    u8 pad[0x10];
    Entry_0021B040() {}
};

struct Array_0021B040 {
    Entry_0021B040 *p;
    Array_0021B040(s32 n) { p = new Entry_0021B040[n]; }
};

struct B_0021B040 {
    s32 count;
    Array_0021B040 entries;
    B_0021B040(s32 n);
};

B_0021B040::B_0021B040(s32 n) : count(n), entries(n)
{
}
