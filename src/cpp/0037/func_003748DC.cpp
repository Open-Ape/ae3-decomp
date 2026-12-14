#include "common.h"

struct Name { u128 q[2]; };
struct B_003748DC;
struct Child {
    u8 data[0x130];

};
extern "C" {
void func_005D7FA4(Child *, B_003748DC *);
extern char D_006B4ED8[];
void func_00374BDC(B_003748DC *);
}

struct B_003748DC {
    void *table;
    Name key;
    Child *child;
    B_003748DC(const Name &);
    void Init(Name name);
};

inline void B_003748DC::Init(Name name)
{
    key = name;
    Child *p = new Child;
    func_005D7FA4(p, this);
    child = p;
    func_00374BDC(this);
}

B_003748DC::B_003748DC(const Name &name)
{
    table = D_006B4ED8;
    Init(name);
}
