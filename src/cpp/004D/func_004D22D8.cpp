#include "common.h"

struct Name { u128 a, b; };

extern "C" {
void **func_00498A38(s32);
void func_00275C90(void *) throw();
void func_004E744C(void **) throw();
void func_004E7668(void **) throw();
void func_004E7848(void **) throw();
void func_004E7A18(void **) throw();
void func_004E7CE8(void **) throw();
void func_0038D4FC(void *) throw();
s32 func_0037052C(s32);
void func_00362D14(s32, u8);
void func_00362C1C(int);
void func_00363028(s32);
void func_00288530(s32);
void func_0038BE74(void *);
void func_00267658(void);
void func_00287460();
void func_00290680(void);
void func_00255498(s32 **);
void func_00255838(void);
void ***func_00281870(void);
void func_002819B0(void ***, Name *);
void func_0036EE10();
s32 func_004D22D8(void);
}

struct Plain { ~Plain() {} };
struct Item { ~Item() { func_00275C90(this); } };
struct ItemHolder { Item *p; ~ItemHolder() { delete p; } };
struct A { ~A() { func_004E744C((void **)this); } };
struct B { ~B() { func_004E7668((void **)this); } };
struct C { ~C() { func_004E7848((void **)this); } };
struct D { ~D() { func_004E7A18((void **)this); } };
struct E { ~E() { func_004E7CE8((void **)this); } };
struct Inner { ~Inner() { func_0038D4FC(this); } };
struct Holder { Inner *p; ~Holder() { func_0038D4FC(p); delete p; } };

struct Pair { u8 pad[0x40]; Item *a; Item *b; ~Pair() { delete a; delete b; } };

extern Holder *D_00647800, *D_00647804, *D_00647808, *D_0064780C;
extern Plain *D_006477F8;
extern Pair *D_006477FC;
extern s32 D_0073B248;
extern s32 D_006477F0;
extern Name D_006DE600;

s32 func_004D22D8(void)
{
    delete D_00647800;
    delete D_00647804;
    delete D_00647808;
    delete D_0064780C;
    delete D_006477F8;
    delete D_006477FC;
    if ((u8)func_0037052C(D_0073B248)) {
        func_00362D14(D_0073B248, 0);
        func_00362C1C(D_0073B248);
        func_00363028(D_0073B248);
    }
    func_00288530(0x21);
    func_00288530(0x12);
    func_0038BE74(&D_006477F0);
    func_00267658();
    func_00287460();
    func_00290680();
    func_00255838();
    Name name = D_006DE600;
    func_002819B0(func_00281870(), &name);
    func_0036EE10();
    return 2;
}
