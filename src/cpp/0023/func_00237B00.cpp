#include "common.h"

extern "C" void _ZdaPv(void *) throw();

struct Ent237 {
    s32 off;
    s32 f4;
};

struct List237 {
    Ent237 *arr;
    s32 n;
    ~List237() { if (arr) _ZdaPv(arr); }
};

struct Rec237 {
    u8 pad[0x68];
    s32 f68;
};

struct Slot237 {
    u8 pad[0xCC];
    bool fCC;
};

extern "C" {
extern u8 D_00649910[];
s32 func_00207F78(void) throw();
Rec237 *func_00290F68(s32 a) throw();
void func_0025CC5C(List237 *out, s32 x) throw();
s32 func_00236508(void) throw();
}

extern "C" void func_00237B00(void)
{
    s32 i = 1;
    List237 l;
    func_0025CC5C(&l, func_00290F68(func_00207F78())->f68);
    for (; i < l.n; i++) {
        ((Slot237 *)(D_00649910 + l.arr[i].off))->fCC = 1;
        if (func_00236508() < 2)
            break;
    }
}
