#include "record_iterator.h"
using namespace record_range;
struct Record64 {
    s128 fields[4];
};
typedef Record64 Element;
typedef Iterator<Element> Iter;
struct Vector {
    Element *start, *finish, *capacity;
};
struct Owner {
    void *field;
    Vector *items;
};
extern "C" Iter func_005E80CC(Vector *, Iter, Iter);
extern "C" void func_005E80BC(u8 *, u8 *, int);
extern "C" void func_005E8078(Vector *);

extern "C" void func_0037CCFC(Owner *self)
{
    Vector *v = self->items;
    if (v) {
        Iter first(v->start);
        Iter last(v->finish);
        func_005E80CC(v, first, last);
        u8 *start = (u8 *)v->start;
        u8 *finish = (u8 *)v->finish;
        func_005E80BC(start, finish, 0);
        func_005E8078(v);
        delete v;
    }
}
