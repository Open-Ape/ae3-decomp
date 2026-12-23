#include "common.h"

typedef struct Name {
    u128 a;
    u128 b;
} Name;

typedef struct Obj {
    u8 pad0[0x130];
    u8 active;
} Obj;

extern char D_006C08D0[];
extern s32 sprintf(char *, const char *, ...);
extern Name Octaword_fromText(const char *);
extern Obj *entities_find_0020B130(Name *);

s32 func_0047EA84(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        Name n;
        char buf[0x20];
        Obj *o;

        sprintf(buf, D_006C08D0, i);
        n = Octaword_fromText(buf);
        o = entities_find_0020B130(&n);
        if (o != 0 && o->active != 0) {
            return i;
        }
    }
    return -1;
}
