/* matching device: -fno-rtti keeps the typeinfo pointer zero in the vtable */
#include "common.h"
struct Name {u128 a,b; Name(const Name &n) { *this = n; }};
extern "C" {
extern Name D_006E7F40,D_006E7F60,D_006E7F80,D_006E7FA0;
void func_00267658();
s32 func_0035E474(u32);
void ***func_00281870();
s32 func_0028197C(void *,Name);
void func_002801EC(void *,int);
int func_001651E4(void *);
void func_00165220(void *);
void func_002819B0(void *,Name);
void *func_002818B8(void *,Name);
void func_002578F0(void *);
void func_0028EA44(void *);
void func_00288530(int);
void func_0025744C(void *);
void func_0028E700(void *);
void func_0025B5F0(void *);
void func_00254FF0(void *);
void func_002A2E54(void *);
void func_0038C18C(void *);
void func_00275C90(void *);
}
struct Item {virtual ~Item();};
struct Root {~Root(){func_00254FF0(this);}};
struct Model {~Model(){func_002A2E54(this);}};
struct View {~View(){func_0038C18C(this);}};
struct Node {~Node(){func_00275C90(this);}};
struct B_0022E72C {
    u8 pad4[0x234];
    u8 sub[0x528];
    int id;
    u8 pad764[12];
    u8 a[0xC0], b[0xC4];
    Root *root; Item *child; Model *model; View *view; int unk; Item *other;
    u8 pad90C[12];
    int ids[2]; Node *nodes[2];
    u8 pad928[0x30]; Node *more[5];
    u8 pad96C[0x68]; int list[24]; int slots[5];
    u8 padA48[0x48]; u8 c[0xC0];
    virtual ~B_0022E72C();
};

B_0022E72C::~B_0022E72C()
{
    if (root) {
        func_00267658();
        delete root;
    }
    func_0035E474(id);
    delete child;
    delete model;
    delete view;
    delete other;
    for (int i=0;i<2;++i) {
        delete nodes[i];
        if (ids[i]) func_002801EC((void *)func_0028197C(func_00281870(),D_006E7F40),ids[i]);
    }
    for (int i=0;i<5;++i) {
        delete more[i];
        if (func_001651E4(&slots[i])) func_00165220(&slots[i]);
    }
    for (int i=0;i<24;++i)
        if (list[i]) func_002801EC((void *)func_0028197C(func_00281870(),D_006E7F60),list[i]);
    void *m = func_00281870();
    func_002819B0(m,D_006E7F80);
    m = func_00281870();
    func_002818B8(m,D_006E7FA0);
    func_002578F0(c);
    func_002578F0(a);
    func_002578F0(b);
    func_0028EA44(sub);
    func_00288530(32);
    func_00288530(6);
    func_00288530(3);
    func_00288530(1);
    func_00288530(33);
    func_0025744C(c);
    func_0025744C(b);
    func_0025744C(a);
    func_0028E700(sub);
    func_0025B5F0(this);
}
