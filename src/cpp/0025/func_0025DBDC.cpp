/* Close slot i: walk its handle once with a cursor and detach the bound object from the default group. */
#include "common.h"

struct Name {
    u128 a, b;
};

extern "C" {
extern const Name D_006EBD70;
void *func_00252E1C(void) throw();
void *func_00252CD8(void *, s32, s32) throw();
void func_0026E704(void *, void *) throw();
void func_0026EA7C(void *) throw();
void func_0026E7D8(void *) throw();
void *func_00281870(void) throw();
s32 func_0028197C(void *, const Name &) throw();
void func_002801EC(s32, s32) throw();
}

struct Cursor {
    u8 pad[0x10];
    Cursor(void *p) { func_0026E704(this, p); }
    ~Cursor() { func_0026E7D8(this); }
};

struct Slots {
    s32 owner;
    s32 x4;
    s32 handle[16];
    s32 bound[16];
};

extern "C" void func_0025DBDC(Slots *self, s32 i);

void func_0025DBDC(Slots *self, s32 i)
{
    s32 *slot = (s32 *)(i * 4 + (s32)self->handle);
    if (*slot != -1) {
        Name n;
        Cursor c(func_00252CD8(func_00252E1C(), self->owner, *slot));
        func_0026EA7C(&c);
        void *g = func_00281870();
        n = D_006EBD70;
        func_002801EC(func_0028197C(g, n), slot[16]);
        slot[16] = 0;
    }
}
