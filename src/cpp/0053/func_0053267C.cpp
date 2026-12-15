#pragma interface
#include "common.h"

extern "C" void func_005328B8(void *) throw();
extern "C" void func_00534CE4(void *) throw();
extern "C" void func_00532EA8(void *) throw();
extern "C" void func_00532F50(void *, int) throw();
extern "C" void func_00532EE8(void *) throw();
extern "C" void func_00533D78(void *) throw();
extern "C" void func_0025D548(void *) throw();
extern "C" void func_00532ED4(void *) throw();
extern "C" void func_002B4490(void *) throw();
extern "C" void func_0038D4FC(void *) throw();
extern "C" void func_00533154(void *) throw();
extern "C" void func_0031986C(void *) throw();
extern "C" void func_005330CC(void *) throw();
extern "C" char D_006AE568[];

struct Item2F0 {
    unsigned char raw[0x50];
};

struct ItemD4 {
    unsigned char raw[0x18];
};

struct C_006B01D8 {
    virtual ~C_006B01D8();
    unsigned char raw[1];
};

C_006B01D8::~C_006B01D8() {
    C_006B01D8 *self = this;
    unsigned char *m;
    func_005328B8(self);
    m = (unsigned char *)self + 0x2E0;
    func_00534CE4(m);
    func_00532EA8((unsigned char *)self + 0x458);
    func_00532EA8((unsigned char *)self + 0x3F8);
    func_00532EA8((unsigned char *)self + 0x398);
    if ((Item2F0 *)(m + 0x10) != 0) {
        Item2F0 *e = (Item2F0 *)(m + 0x10) + 2;
    top0:
        if ((Item2F0 *)(m + 0x10) != e) {
            e--;
            func_00532F50(e, 1);
            func_00532EE8(e);
            goto top0;
        }
    }
    func_00533D78((unsigned char *)self + 0x140);
    func_0025D548((unsigned char *)self + 0x1B8);
    func_00532ED4((unsigned char *)self + 0x1A0);
    func_002B4490((unsigned char *)self + 0x140);
    func_0038D4FC((unsigned char *)self + 0x140);
    m = (unsigned char *)self + 0x70;
    func_00533154(m);
    if ((ItemD4 *)(m + 0x64) != 0) {
        ItemD4 *e = (ItemD4 *)(m + 0x64) + 2;
    top1:
        if ((ItemD4 *)(m + 0x64) != e) {
            e--;
            func_0031986C(e);
            goto top1;
        }
    }
    func_002B4490(m);
    func_0038D4FC(m);
    func_005330CC((unsigned char *)self + 0x20);
    *(void **)self = D_006AE568;
}
