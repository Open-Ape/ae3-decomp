#include "common.h"

/* Registers four entries named by the strings in D_0063F8F0: each gets a parameter block (100, name, 30, 20, 200,
 * 350, 16, 0, 0) handed to scrollConsoles_add. The temporary Name is zeroed through its constructor as whole
 * NameWord unions; because the union has a char-pointer member, those stores may alias the string-table load,
 * which keeps 'lw a1' after the second zero store exactly like retail. */

union NameWord {
    u128 v;
    const char *s;
};
struct Name {
    NameWord a, b;
    Name() : a(), b() {}
};

extern "C" {
extern const char *D_0063F8F0[4];
s32 Octaword_fromText(Name *n, const char *s) throw();
s32 scrollConsoles_add(void *p) throw();
}

struct Param {
    s32 f0;
    u128 name[2];
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    u8 f48;
    s32 f4C;
};

/* Creates the four usual consoles default, lua, trap and sound; called once when the list of consoles is created. */
extern "C" void scrollConsoles_addDefaults(void)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        Param p;
        p.f48 = 0;
        p.f4C = 0;
        p.f0 = 100;
        Name n;
        p.f30 = 30;
        p.f34 = 20;
        p.name[0] = 0;
        p.f38 = 200;
        p.name[1] = 0;
        p.f3C = 350;
        p.f40 = 16;
        Octaword_fromText(&n, D_0063F8F0[i]);
        p.name[0] = n.a.v;
        p.name[1] = n.b.v;
        scrollConsoles_add(&p);
    }
}
