// Sg2: if the voice/handle id at 0x0 is valid (sh_isValid), returns the value at 0x18, mapped through the
// byte table at +0x54 of the handle's work (sh_getPointer) when that table is present; 0 otherwise.
// The 64-bit temporary gives retail's dsll32/dsra32 truncation after the join; the success path returning
// inside the if (return 0 last) keeps the result in v0.
#include "common.h"

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    u8 *f54;
} Sg2Work;

typedef struct {
    s32 f0;
    u8 pad4[0x14];
    s32 f18;
} Sg2Obj;

s32 sh_isValid(s32);
Sg2Work *sh_getPointer(s32);

s32 Sg2Mod_mapVelocity(Sg2Obj *p)
{
    Sg2Work *w;
    s64 r;

    if (sh_isValid(p->f0) != 0) {
        w = sh_getPointer(p->f0);
        if (w->f50 == 0)
            r = p->f18;
        else
            r = w->f54[p->f18];
        return r;
    }
    return 0;
}
