#include "common.h"

/* The four source matrices and the destination follow the observed 64-byte stride. */
struct Matrix { s128 row[4]; };
struct Model { u8 pad[0x30]; u8 visible; };
struct Owner {
    Model *model;
    s32 count;
    u8 pad[8];
    Matrix current;
    s32 id;
    u8 gap[0x4C];
    Matrix transforms[4];
    u8 names[8];
    void *controller;
    u8 gap1AC[8];
    void *extra;
};
struct Object {
    Owner *owner;
    u8 pad[0x4C];
    void *context;
    u8 gap[12];
    u8 local[0x70];
    s32 value;
};

extern "C" {
extern const char D_00719FD0[], D_00719FE0[];
s32 MessagePipe_takeText(void *, const char *);
void func_0037B08C(void **);
Matrix *func_0037A1CC(void *);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
s32 func_00267F8C(Model *, Matrix *);
u8 func_00384EF8(void *, Matrix *, s32);
void *func_00268A50(Model *);
s32 func_002460A0(void *, void *);
s32 func_002689F8(Model *);
s32 func_00285C44(s32, void *, s32, s32);
void func_0037E854(Object *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" void func_0037E9BC(Object *p)
{
    if (p->owner->count > 0) {
        if (MessagePipe_takeText(p->owner->names, D_00719FD0))
            p->owner->model->visible = 0;
        else if (MessagePipe_takeText(p->owner->names, D_00719FE0))
            p->owner->model->visible = 1;
    }
    func_0037B08C(&p->owner->controller);
    Owner *out = p->owner;
    Matrix *local = func_0037A1CC(p->local);
    out->current = *local * p->owner->transforms[3] * p->owner->transforms[2]
                          * p->owner->transforms[1] * p->owner->transforms[0];
    func_00267F8C(p->owner->model, &p->owner->current);
    if (p->owner->extra)
        func_00384EF8(p->owner->extra, &p->owner->current, 0);
    func_002460A0(func_00268A50(p->owner->model), p->context);
    Owner *owner = p->owner;
    owner->id = func_00285C44(func_002689F8(owner->model), p->context, p->value, 0);
    func_0037E854(p);
}
