// Constructor of a small object (vtable D_006A5D98) holding a 32-byte name: the name member is first built
// from Octaword_fromText(D_006CD608) (the empty name), then assigned from the argument; flag byte 0x30 and word
// 0x34 cleared.
#include "common.h"

struct Name { u128 a, b; };

extern "C" {
extern char D_006A5D98[];
extern char D_006CD608[];
Name Octaword_fromText(const char *s) throw();
}

struct Place {};
inline void *operator new(unsigned int, void *p, Place) { return p; }

struct Obj {
    void *vt;
    u8 pad4[0xC];
    Name name;
    bool b30;
    u8 pad31[3];
    s32 f34;
    Obj(const Name &n) : vt(D_006A5D98), name(Octaword_fromText(D_006CD608))
    {
        name = n;
        f34 = 0;
        b30 = false;
    }
};

extern "C" void func_0049C5CC(Obj *self, const Name *n)
{
    new (self, Place()) Obj(*n);
}
