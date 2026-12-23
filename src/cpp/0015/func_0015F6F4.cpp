#include "common.h"

struct Name { u128 a, b; };
struct Self { u8 pad[0x40]; u8 f40[0xB8]; void *fF8; };

extern "C" {
extern char D_006CD608[];
Name Octaword_fromText(const char *s) throw();
s32 func_0036C3B4(void *self, void *buf, s32 size, s32 mode) throw();
s32 func_00166330(void *p) throw();
s32 func_0049CE4C(void *p) throw();
}

struct B_0036C308 {
    B_0036C308();
    virtual void key();
    virtual ~B_0036C308();
    s32 f4;
};
struct C_006A5C50 : B_0036C308 {
    C_006A5C50(Self *o) : owner(o), fC(0), name(Octaword_fromText(D_006CD608))
    {
        p = &flags;
        b34 = 0;
        b35 = 0;
        flags = 0;
    }
    virtual void key();
    virtual ~C_006A5C50() {}
    Self *owner;
    s32 fC;
    Name name;
    u32 *p;
    u8 b34;
    u8 b35;
    u8 pad36[10];
    u32 flags;
};

extern "C" s32 func_0015F6F4(Self *self, void *buf, s32 size)
{
    C_006A5C50 obj(self);
    func_0036C3B4(&obj, buf, size, 1);
    if (obj.flags & 0x8000)
        return 0x8000;
    func_00166330(self->f40);
    return func_0049CE4C(self->fF8);
}
