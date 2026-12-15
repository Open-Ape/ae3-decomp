#include "common.h"

struct Snd2B1;
extern "C" {
void func_0038D4FC(Snd2B1 *s) throw();
void _ZdlPv(void *p) throw();
void func_00288530(s32 id) throw();
}

struct Snd2B1 {
    ~Snd2B1() { func_0038D4FC(this); }
    static void operator delete(void *p) { _ZdlPv(p); }
};

struct Sub2B1 {
    u8 pad[0x40];
    Snd2B1 *arr[8];
};

struct Obj2B1 {
    s32 f0;
    Sub2B1 sub;
};

extern "C" void func_002B1848(Obj2B1 *self)
{
    s32 i = 0;
loop:
    {
        Sub2B1 *sub = &self->sub;
        Snd2B1 **pp = (Snd2B1 **)((u8 *)(i * 4 + (s32)sub) + 0x40);
        i++;
        if (*pp) {
            func_0038D4FC(*pp);
            delete *pp;
            *pp = 0;
        }
    }
    if (i < 8)
        goto loop;
    func_00288530(0x17);
}
