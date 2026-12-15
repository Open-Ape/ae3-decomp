#include "common.h"

struct Name { u128 a, b; };

struct Actor_0047EB4C {
    u8 pad0[0x58];
    s32 state;
};

extern "C" char D_006C08D0[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" void func_0035AB88(Name *, const char *) throw();
extern "C" Actor_0047EB4C *func_0020B130(const Name *) throw();

extern "C" bool func_0047EB4C()
{
    Name name;
    char buf[32];
    s32 i = 0;
    do {
        sprintf(buf, D_006C08D0, i++);
        func_0035AB88(&name, buf);
        Actor_0047EB4C *a = func_0020B130(&name);
        if (a != 0 && a->state != 3) {
            return false;
        }
    } while (i < 3);
    return true;
}
