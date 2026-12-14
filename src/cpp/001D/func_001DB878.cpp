// Constructor of the class with vtable D_006AD4A0: tags "FIDH" and "FIDT", no link, and the next non-zero serial
// number. Retail keeps both constructor copies: the base-object one (C2) at 0x001DB878 and the complete-object one
// (C1) at 0x001DB8D0.
#include "common.h"

extern "C" {
extern char D_006AD4A0[];
extern s32 D_0063F7E8;
}

static inline s32 NextSerial()
{
    if (++D_0063F7E8 == 0) {
        D_0063F7E8 = 1;
    }
    return D_0063F7E8;
}

struct C_006AD498 {
    void *vtbl;
    s32 headTag;
    s32 serial;
    void *fC;
    s32 f10;
    s32 f14;
    s32 tailTag;
    C_006AD498();
};

C_006AD498::C_006AD498()
{
    vtbl = D_006AD4A0;
    headTag = 0x48444946;
    fC = 0;
    f10 = -1;
    tailTag = 0x54444946;
    serial = NextSerial();
}
