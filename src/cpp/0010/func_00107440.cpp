#include "common.h"

struct Res_00107440 {
    virtual ~Res_00107440();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual f32 length();
};
struct Holder_00107440 {
    Res_00107440 *p;
    ~Holder_00107440() { delete p; }
};

struct Timer_00107440 {
    u8 pad0[0x20];
    bool done;
    u8 pad21[3];
    f32 time;
};

extern "C" {
extern f32 D_00635488;
void *func_0025F0CC(void) throw();
void func_0025F5DC(Holder_00107440 *, void *) throw();
void *func_0025F14C(void *, void *) throw();
}

extern "C" f32 func_00107440(Timer_00107440 *self)
{
    self->done = false;
    void *src = func_0025F14C(func_0025F0CC(), self);
    Holder_00107440 *h = (Holder_00107440 *)operator new(sizeof(Holder_00107440));
    func_0025F5DC(h, src);
    f32 len = h->p->length();
    delete h;
    self->time += D_00635488;
    if (len <= self->time) {
        self->time = 0.0f;
        self->done = true;
    }
    return self->time;
}
