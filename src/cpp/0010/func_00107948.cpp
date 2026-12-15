#include "common.h"

struct Key_00107948 { u128 a, b, c; };

struct Res_00107948 {
    virtual ~Res_00107948();
    virtual void f2();
    virtual s32 count();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void sample(f32 t, Key_00107948 *out, s32 flags);
};
struct Holder_00107948 {
    Res_00107948 *p;
    ~Holder_00107948() { delete p; }
};

struct Timer_00107948 {
    u8 pad0[0x24];
    f32 time;
};

extern "C" {
void *func_0025F0CC(void) throw();
void func_0025F5DC(Holder_00107948 *, void *) throw();
void *func_0025F14C(void *, void *) throw();
}

extern "C" void func_00107948(Timer_00107948 *self, s32 idx, Key_00107948 *out)
{
    void *src = func_0025F14C(func_0025F0CC(), self);
    Holder_00107948 *h = (Holder_00107948 *)operator new(sizeof(Holder_00107948));
    func_0025F5DC(h, src);
    Key_00107948 *keys = new Key_00107948[h->p->count()];
    h->p->sample(self->time, keys, 0x111);
    *out = keys[idx];
    delete h;
    delete keys;
}
