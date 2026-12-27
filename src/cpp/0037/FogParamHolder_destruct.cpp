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
extern "C" Iter vector_erase_FogParam(Vector *, Iter, Iter);
extern "C" void vector_destroyRange_FogParam(u8 *, u8 *, int);
extern "C" void vector_free_FogParam(Vector *);

/* Frees the list of fog settings; called when the shared stage object is removed. */
extern "C" void FogParamHolder_destruct(Owner *self)
{
    Vector *v = self->items;
    if (v) {
        Iter first(v->start);
        Iter last(v->finish);
        vector_erase_FogParam(v, first, last);
        u8 *start = (u8 *)v->start;
        u8 *finish = (u8 *)v->finish;
        vector_destroyRange_FogParam(start, finish, 0);
        vector_free_FogParam(v);
        delete v;
    }
}
