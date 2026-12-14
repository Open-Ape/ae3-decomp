// func_0053ED68 / func_0053EF84: complete and deleting destructors of a placeholder class (vtable D_006B0330, base
// vtable D_006AE568 restored at the end); the base-object copy is not in the retail program.
#include "common.h"

extern "C" {
void _ZdlPv(void *);
void func_0038D4FC(void *) throw();
void func_0053F634(void *) throw();
void func_0053F648(void *) throw();
void func_0053F698(void *) throw();
void func_0053F6E8(void *) throw();
void func_0053F738(void *) throw();
void func_0053F788(void *) throw();
void func_0053F7D8(void *) throw();
void func_00254FF0(void *) throw();
void func_00319968(void *) throw();
void func_0031986C(void *) throw();
void func_00288530(s32) throw();
void func_0038BE74(void *) throw();
void func_0036EE10(void) throw();
void func_0020B944(s32) throw();
void *func_00252E1C(void) throw();
void *func_00252CD8(void *, s32, s32) throw();
void func_00252C88(void *, s32) throw();
void func_0026E704(void *, void *) throw();
void func_0026EA7C(void *) throw();
void func_0026E7D8(void *) throw();
extern s32 D_006926F0;
extern char D_006AE568[];
}

struct Inner { ~Inner() { func_0053F634(this); } };
struct Holder { Inner *p; ~Holder() { func_0038D4FC(p); delete p; } };
struct T1 { ~T1() { func_0053F648(this); } };
struct T2 { ~T2() { func_0053F698(this); } };
struct T3 { ~T3() { func_0053F6E8(this); } };
struct T4 { ~T4() { func_0053F738(this); } };
struct T5 { ~T5() { func_0053F788(this); } };
struct T6 { ~T6() { func_0053F7D8(this); } };
struct Scene { ~Scene() { func_00254FF0(this); } };
struct Elem {
    u8 pad[0x18];
};
struct Table {
    Elem e[2];
    ~Table()
    {
        register Elem *p asm("s1") = e + 2; /* matching device: register pin */
        func_00319968(&e[0]);
        func_00319968(&e[1]);
        while (e != p) {
            --p;
            func_0031986C(p);
        }
    }
};
struct Cursor {
    u8 pad[0x10];
    Cursor(void *p) { func_0026E704(this, p); }
    ~Cursor() { func_0026E7D8(this); }
};

extern "C" {
extern Holder *D_006926FC;
extern T1 *D_006926F8;
extern T2 *D_00692700;
extern T3 *D_00692704;
extern T4 *D_00692708;
extern T5 *D_0069270C;
extern T6 *D_00692710;
extern Table *D_00692714;
}

struct B_0053ED68 {
    s32 f4;
    Scene *scene;
    s32 handle;
    u8 pad10[0x30];
    bool active;
    s32 f44;
    s32 f48;
    virtual void key();
    virtual ~B_0053ED68();
};

B_0053ED68::~B_0053ED68()
{
    if (active) {
        delete D_006926FC;
        delete D_006926F8;
        delete D_00692700;
        delete D_00692704;
        delete D_00692708;
        delete D_0069270C;
        delete D_00692710;
        func_00288530(15);
        func_0038BE74(&D_006926F0);
        delete scene;
        func_0036EE10();
        active = false;
    }
    func_0020B944(handle);
    if (D_00692714) {
        delete D_00692714;
        void *mgr = func_00252E1C();
        if (f48 >= 0) {
            Cursor c(func_00252CD8(mgr, f44, f48));
            func_0026EA7C(&c);
        }
        func_00252C88(mgr, f44);
    }
    *(void **)this = D_006AE568;
}
extern "C" void func_0053ED68(B_0053ED68 *) __attribute__((alias("_ZN10B_0053ED68D1Ev")));
extern "C" void func_0053EF84(B_0053ED68 *) __attribute__((alias("_ZN10B_0053ED68D0Ev")));
