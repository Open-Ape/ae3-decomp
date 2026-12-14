#include "record_iterator.h"
using namespace record_range;
struct Record96 {
    s128 fields[6];
};
typedef Record96 Element;
typedef Iterator<Element> Iter;
struct Vector {
    Element *start, *finish, *capacity;
};
struct Owner {
    void *field;
    Vector *items;
};
extern "C" Iter func_005E8378(Vector *, Iter, Iter);
extern "C" void func_005E8368(u8 *, u8 *, int);
extern "C" void func_005E8318(Vector *);

extern "C" void func_0037D2BC(Owner *self)
{
    Vector *v = self->items;
    if (v) {
        Iter first(v->start);
        Iter last(v->finish);
        func_005E8378(v, first, last);
        u8 *start = (u8 *)v->start;
        u8 *finish = (u8 *)v->finish;
        func_005E8368(start, finish, 0);
        func_005E8318(v);
        delete v;
    }
}
