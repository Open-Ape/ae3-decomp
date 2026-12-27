#include "record_iterator.h"

struct Element {
    int value;
    Element(const Element &e) : value(e.value) {}
};
#define VECTOR_INSERT vector_insert_EffectIterator
#define COPY_UNINITIALIZED vector_copyNew_EffectIterator
#define INDEXED_LAST
#include "record_vector_insert.inc"
