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
extern "C" Iter vector_erase_LightParam(Vector *, Iter, Iter);
extern "C" void vector_destroyRange_LightParam(u8 *, u8 *, int);
extern "C" void vector_free_LightParam(Vector *);

/* Frees the list of light settings; called when the shared stage object is removed. */
extern "C" void LightHolder_destruct(Owner *self)
{
    Vector *v = self->items;
    if (v) {
        Iter first(v->start);
        Iter last(v->finish);
        vector_erase_LightParam(v, first, last);
        u8 *start = (u8 *)v->start;
        u8 *finish = (u8 *)v->finish;
        vector_destroyRange_LightParam(start, finish, 0);
        vector_free_LightParam(v);
        delete v;
    }
}
