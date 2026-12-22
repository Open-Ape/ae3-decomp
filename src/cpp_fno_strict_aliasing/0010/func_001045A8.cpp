/* matching device: -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"

typedef unsigned int size_t;
void *operator new(size_t);

struct Name {
    u128 a, b;
    Name(const Name &o) { a = o.a; b = o.b; }
};
struct App_001045A8 {
    void *vt;
    u8 pad4[0x5C - 0x4];
    void *unk5C;
};

extern "C" {
extern void *D_006A2ED0;
extern const Name D_006B82C0;
extern char D_006B82E0[];
extern u8 D_0072DBDC;
extern u8 D_0062FBA0[];
void func_00111B14(App_001045A8 *, void *) throw();
void func_0010FEDC(void) throw();
void func_00364890(Name) throw();
void func_0010DB50(const char *) throw();
void func_00442374(void *) throw();
void func_00442150(void *) throw();
void func_0010DB3C(void *, s32) throw();
}

extern "C" App_001045A8 *func_001045A8(void *arg)
{
    App_001045A8 *a = (App_001045A8 *)operator new(0x60);
    func_00111B14(a, arg);
    a->vt = &D_006A2ED0;
    func_0010FEDC();
    D_0072DBDC = 1;
    func_00364890(D_006B82C0);
    func_0010DB50(D_006B82E0);
#ifdef VERSION_SCPS_15096
    void *x = operator new(0x2170);
#else
    void *x = operator new(0x21A0);
#endif
    func_00442374(x);
    a->unk5C = x;
    func_00442150(operator new(0x270));
    func_0010DB3C(D_0062FBA0, 15);
    return a;
}
