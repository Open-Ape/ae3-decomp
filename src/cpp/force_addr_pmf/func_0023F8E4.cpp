// Constructor of C_006AEB80: no selection, both of its two slots empty. Retail keeps both constructor copies: the
// base-object one (C2) at 0x0023F8E4 and the complete-object one (C1) at 0x0023F930.
#include "common.h"

extern "C" {
extern char D_006AEB88[];
}

struct Slot_0023F8E4 {
    s32 value;
    s32 id;
};

struct C_006AEB80 {
    void *vtbl;
    Slot_0023F8E4 slots[2];
    s32 f14;
    s32 f18;
    bool f1C;
    bool f1D;
    C_006AEB80();
};

C_006AEB80::C_006AEB80()
{
    s32 i;

    vtbl = D_006AEB88;
    f14 = 0;
    f18 = -1;
    f1C = false;
    f1D = false;
    for (i = 0; i < 2; i++) {
        slots[i].value = 0;
        slots[i].id = -1;
    }
}
