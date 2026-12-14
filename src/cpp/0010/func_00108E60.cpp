// Constructor of a table of eight 128-byte entries: each entry is cleared and takes the next 64-bit serial number;
// the table starts empty. Retail keeps both constructor copies: the base-object one (C2) at 0x00108E60 and the
// complete-object one (C1) at 0x00108EB0.
#include "common.h"

extern "C" {
extern s64 D_006A2F28;
}

static inline s64 NextSerial_00108E60()
{
    return D_006A2F28++;
}

struct Entry_00108E60 {
    u128 f0;
    u128 f10;
    s32 f20;
    u128 f30;
    s64 serial;
    u8 pad48[0x38];
    Entry_00108E60()
    {
        f20 = 0;
        f0 = 0;
        f10 = 0;
        f30 = 0;
        serial = NextSerial_00108E60();
    }
};

struct B_00108E60 {
    s32 count;
    bool f4;
    Entry_00108E60 entries[8];
    B_00108E60();
};

B_00108E60::B_00108E60()
{
    count = 0;
    f4 = false;
}
