#include "common.h"

typedef struct {
    u8 pad[0x20];
    f32 unk20;
    f32 unk24;
} Sg2Unk;

s32 sh_isValid(s32);
Sg2Unk *sh_getPointer(s32);

/* Tells whether a sound effect has waited long enough for its next event. */
s32 Sg2Sep_isEventDue(s32 arg0) {
    Sg2Unk *p;

    if (sh_isValid(arg0) != 0) {
        p = sh_getPointer(arg0);
        if (p->unk20 >= p->unk24) {
            return 1;
        }
    }
    return 0;
}
