#include "common.h"

struct Name { u128 a, b; };

extern "C" {
extern char D_006A3CF0[];
Name Octaword_fromText(const char *s) throw();
void func_0020B498(void *self, const Name &n) throw();
s128 func_0010FC30(const char *, const char *) throw();
void func_0020B8F0(void *self) throw();
void func_00108990(const char *, f32) throw();
}

struct Obj_110C88 {
    void *vt;
    u8 pad4[0x2C];
    u128 cam;
    u128 ref;
    u8 pad50[0x50];
    Obj_110C88(const Name &n)
    {
        func_0020B498(this, n);
        vt = D_006A3CF0;
        u128 c = func_0010FC30("antenna", "_cam");
        u128 r = func_0010FC30("antenna", "_ref");
        cam = c;
        ref = r;
    }
};

extern "C" void func_00110C88(void)
{
    Obj_110C88 *o = new Obj_110C88(Octaword_fromText("antenna"));
    func_0020B8F0(o);
    func_00108990("antenna", 0.0f);
}
