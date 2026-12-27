/* matching device: -Os -G0 -fno-thread-jumps for instruction scheduling and register allocation. */
// PlayerBody_getMotionName: returns a function-local static Name (guard D_00741F90) set to the name made from str, with byte 4
// replaced by the mode letter: 'h' for mode 2 when str starts with "std", 's' for mode 0, 'w' otherwise
// (mode -1 takes the object's own mode at +0x848).
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    union {
        v4si v[2];
        char c[32];
    };
    Name() {}
};

struct Obj {
    u8 pad[0x848];
    s32 mode;
};

extern "C" Name Octaword_fromText(const char *) throw();
extern "C" int strncmp(const char *, const char *, unsigned int) throw();

extern "C" const Name *PlayerBody_getMotionName(Obj *obj, const char *str, s32 mode)
{
    static Name s;
    s32 original = mode;
    /* matching device: preserve the mode in s0 across the name copy. */
    register s32 saved asm("s0") = mode;

    if (original == -1) saved = obj->mode;
    s = Octaword_fromText(str);
    if (saved == 2 && strncmp(str, "std", 3) != 0)
        saved = 0;
    /* matching device: keep ch in t6 across its uses. */
    register char ch asm("t6") = saved == 2 ? 'h' : saved == 0 ? 's' : 'w';
    /* matching device: finish the mode selection before the store. */
    __asm__("" : "+r"(ch));
    asm("" : : : "memory"); /* matching device: barrier */
    /* matching device: keep this store at the field update. */
    *(volatile __typeof__(s.c[4]) *)&(s.c[4]) = ch;
    return &s;
}
