// func_002226D0: func_0026FAE8 on table D_00649910 with mode 1 at base[0] + offset, then the D_006E4F90 name through
// func_00362178, then func_002223F8(self, 0xB4).
#include "common.h"

struct Name {
    s128 a, b;
};
struct Table {
    u8 pad[0x88];
    s32 base[2];
};

extern Table D_00649910;
extern const char D_006E4F90[];
extern "C" Name Octaword_fromText(const char *) throw();
extern "C" s32 func_00362178(const Name &);
extern "C" void func_0026FAE8(Table *, s32, s32);
extern "C" void func_002223F8(void *, s32);

extern "C" void func_002226D0(void *self, s32 offset)
{
    func_0026FAE8(&D_00649910, 1, D_00649910.base[0] + offset);
    func_00362178(Octaword_fromText(D_006E4F90));
    func_002223F8(self, 0xB4);
}
