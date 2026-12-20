#include "common.h"

/* The key pairs, matrix and four-byte handle follow the handle replacement calls. */
struct Name { u128 a, b; };
struct Matrix { u128 row[4]; };
struct Handle { char id[4]; };
struct Object {
    Name first, second, key;
    Handle handle;
    s32 index, state, previous;
};

extern "C" {
s32 func_00256444(void *, const Name &);
void func_00441F40(Matrix *);
void func_00256490(void *, s32, Matrix *);
s32 func_001651E4(Handle *);
void func_0016525C(Handle *, s32);
Handle *func_0016563C(Handle *, Name *, Matrix *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, Matrix *);

void func_0039B784(Object *p, void *owner)
{
    if (p->index < 0)
        p->index = func_00256444(owner, p->key);
    if (p->state < 0)
        return;
    Matrix m;
    func_00441F40(&m);
    func_00256490(owner, p->index, &m);
    if (p->state != p->previous) {
        if (func_001651E4(&p->handle))
            func_0016525C(&p->handle, 3);
        Name name;
        if (p->state == 2)
            name = p->first;
        else if (p->state == 3)
            name = p->second;
        else {
            if ((u32)p->state < 2)
                p->previous = p->state;
            return;
        }
        Handle h;
        Name arg = name;
        func_0016563C(&h, &arg, &m);
        p->handle = h;
        p->previous = p->state;
    } else if (func_001651E4(&p->handle)) {
        func_0015DF6C(func_001652A8(&p->handle), &m);
    }
}
}
