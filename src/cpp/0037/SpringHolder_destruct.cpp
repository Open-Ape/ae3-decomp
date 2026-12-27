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
extern "C" Iter vector_erase_SpringParam(Vector *, Iter, Iter);
extern "C" void vector_destroyRange_SpringParam(u8 *, u8 *, int);
extern "C" void vector_free_SpringParam(Vector *);

/* Frees the list of spring settings; called when the shared stage object is removed. */
extern "C" void SpringHolder_destruct(Owner *self)
{
    Vector *v = self->items;
    if (v) {
        Iter first(v->start);
        Iter last(v->finish);
        vector_erase_SpringParam(v, first, last);
        u8 *start = (u8 *)v->start;
        u8 *finish = (u8 *)v->finish;
        vector_destroyRange_SpringParam(start, finish, 0);
        vector_free_SpringParam(v);
        delete v;
    }
}
