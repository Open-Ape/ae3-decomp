#include "common.h"

struct Name { u128 a, b; };

extern "C" {
extern char D_006B3EC0[];
s32 func_003705AC(void) throw();
void func_001EF084(void *self, s32 a) throw();
void *func_0041B800(s32 size) throw();
void func_005B6250(void *p, s32 a) throw();
void func_0035D538(void *self, f32 f) throw();
Name Octaword_fromText(const char *s) throw();
}

struct Obj {
    void *vt;
    s32 pad[4];
    void *p;
    u8 flag;
    u8 pad2[7];
    Name name;
};



extern "C" void func_0035CA54(Obj *self, s32 arg)
{
    void *p;

    func_001EF084(self, func_003705AC());
    self->vt = D_006B3EC0;
    self->flag = 0;
    p = func_0041B800(0x2C);
    func_005B6250(p, arg);
    self->p = p;
    func_0035D538(self, 1.0f);
    self->name = Octaword_fromText("noname-bgm");
}
