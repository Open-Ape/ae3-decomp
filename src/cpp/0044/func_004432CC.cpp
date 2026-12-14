// Builds a table of eight 80-byte entries in place: each entry is cleared and takes the next 64-bit serial number
// (the entry constructor of func_00108E60's table); the table starts empty.
#include "common.h"

extern "C" {
extern s64 D_006A2F28;
}

/* placement form without throw(): no null test on the result */
inline void *operator new(unsigned int, void *p) { return p; }

static inline s64 NextSerial()
{
    return D_006A2F28++;
}

struct Entry {
    u128 f0;
    u128 f10;
    s32 f20;
    u128 f30;
    s64 serial;
    Entry()
    {
        f20 = 0;
        f0 = 0;
        f10 = 0;
        f30 = 0;
        serial = NextSerial();
    }
};

struct Table {
    Entry entries[8];
    s32 count;
    Table() { count = 0; }
};

extern "C" void func_004432CC(void *p)
{
    new (p) Table;
}
