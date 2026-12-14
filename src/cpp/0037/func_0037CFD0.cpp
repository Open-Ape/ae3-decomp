#include "record_iterator.h"
using namespace record_range;
struct Record80 {
    s128 fields[5];
};
typedef Record80 Element;
typedef Iterator<Element> Iter;
struct Vector {
    Element *start, *finish, *capacity;
};
struct Owner {
    void *field;
    Vector *items;
};
extern "C" Iter func_005E8218(Vector *, Iter, Iter);
extern "C" void func_005E8208(u8 *, u8 *, int);
extern "C" void func_005E81B8(Vector *);

extern "C" void func_0037CFD0(Owner *self)
{
    Vector *v = self->items;
    if (v) {
        Iter first(v->start);
        Iter last(v->finish);
        func_005E8218(v, first, last);
        u8 *start = (u8 *)v->start;
        u8 *finish = (u8 *)v->finish;
        func_005E8208(start, finish, 0);
        func_005E81B8(v);
        delete v;
    }
}
