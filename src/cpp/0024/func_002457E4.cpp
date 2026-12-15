#include "common.h"

struct Ctx_002457E4 {
    u8 b[1];
};

struct Elem_002457E4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Run(Ctx_002457E4 *ctx);
    u8 pad[0x80 - 4];
};

struct Obj_002457E4 {
    Elem_002457E4 *begin;
    Elem_002457E4 *end;
    u8 pad8[4];
    Ctx_002457E4 ctx;
};

extern "C" {
void func_00239924(Ctx_002457E4 *);
void func_002457E4(Obj_002457E4 *o);
}

void func_002457E4(Obj_002457E4 *o)
{
    for (Elem_002457E4 *e = o->begin; e != o->end; e++) {
        e->Run(&o->ctx);
        s32 sizes[4];
        sizes[0] = 0x30;
        sizes[1] = 0x70;
        sizes[2] = 0x80;
        sizes[3] = 0x40;
    }
    func_00239924(&o->ctx);
}
