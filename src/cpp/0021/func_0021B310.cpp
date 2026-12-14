// Destructor of an object that owns three heap items and a tail member at 0x20: destroys and deletes the items,
// then destroys the tail. Retail keeps both destructor copies: the base-object one (D2) at 0x0021B310 and the
// complete-object one (D1) at 0x0021B384.
#include "common.h"

struct Item_0021B310;
struct Tail_0021B310;
extern "C" {
void func_0021B14C(Item_0021B310 *) throw();
void func_0021AFB0(Tail_0021B310 *) throw();
}

struct Item_0021B310 {
    s32 f0;
    ~Item_0021B310() { func_0021B14C(this); }
};

struct Tail_0021B310 {
    s32 f0;
    ~Tail_0021B310() { func_0021AFB0(this); }
};

struct B_0021B310 {
    s32 f0;
    Item_0021B310 *items[3];
    u8 pad10[0x10];
    Tail_0021B310 tail;
    ~B_0021B310();
};

B_0021B310::~B_0021B310()
{
    for (s32 i = 0; i < 3; i++) {
        delete items[i];
    }
}
