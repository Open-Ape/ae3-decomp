/* matching device: -fno-strict-aliasing orders the guard and member stores */
#include "common.h"

struct B_0024BA80 {
    B_0024BA80() throw();
#ifdef VERSION_SCPS_15096
    u8 pad[0x78];
#else
    u8 pad[0x188];
#endif
    s32 a;
    u8 pad18C[0x70];
    s32 b;
};
extern "C" void func_0031A1B4(void *);
extern "C" s32 func_0021AF60();
extern "C" int atexit(void (*)());
extern "C" s8 D_0072D390;
extern "C" B_0024BA80 D_00772180;
inline void *operator new(unsigned int, void *p) { return p; }

struct Child { virtual ~Child(); };
struct Obj {
    void *vt;
    u8 pad[0x34];
    u8 group[0x68];
    u8 member[0x7C];
    Child *first, *second;
};
extern "C" {
extern char D_006ADFA8[], D_006A5AE8[];
void func_002841B0(u8);
void func_002B5700(void *);
void func_002B4490(void *);
void func_0038D4FC(void *);
}

extern "C" void func_004E2054(Obj *self)
{
    void *group = self->group;
    self->vt = D_006ADFA8;
    if (!D_0072D390) {
        B_0024BA80 *p = new (&D_00772180) B_0024BA80;
        p->a = 0;
        p->b = 0;
        D_0072D390 = 1;
        atexit((void (*)())func_0021AF60);
    }
    func_0031A1B4(&D_00772180);
    delete self->first;
    delete self->second;
    func_002841B0(1);
    func_002B5700(self->member);
    func_002B4490(group);
    func_0038D4FC(group);
    self->vt = D_006A5AE8;
    ::operator delete(self);
}
