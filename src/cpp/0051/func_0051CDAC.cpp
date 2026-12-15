#include "common.h"

struct Mtx_0051CDAC {
    u128 r[4];
};

struct Model_0051CDAC {
    u8 pad0[0xE0];
    Mtx_0051CDAC local;
    u8 pad120[0x1C0];
    Mtx_0051CDAC world;
    Mtx_0051CDAC World() const { return world; }
    Mtx_0051CDAC Local() const { return local; }
};

extern "C" void func_00253E1C(void *) throw();
extern "C" void func_00253F20(void *) throw();

struct Ctx_0051CDAC {
    s32 pad0;
    Model_0051CDAC *model;
    s32 pad8[2];
    Ctx_0051CDAC() { func_00253E1C(this); }
    ~Ctx_0051CDAC() { func_00253F20(this); }
};

struct Source_0051CDAC {
    virtual bool Ready() throw();
    virtual void v1() throw();
    virtual bool Get(Ctx_0051CDAC *) throw();
};

struct Obj_0051CDAC {
    Source_0051CDAC *src;
    bool done;
    bool ready;
    u8 pad6[0xA];
    Mtx_0051CDAC world;
    Mtx_0051CDAC local;
};

extern "C" void func_0051CDAC(Obj_0051CDAC *self)
{
    if (self->done) {
        return;
    }
    self->ready = self->src->Ready();
    if (self->ready) {
        Ctx_0051CDAC ctx;
        self->src->Get(&ctx);
        self->world = ctx.model->World();
        self->local = ctx.model->Local();
    }
    self->done = true;
}
