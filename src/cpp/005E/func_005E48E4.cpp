#include "record_iterator.h"

struct Element {
    int value;
    Element(const Element &e) : value(e.value) {}
};
#define VECTOR_INSERT func_005E48E4
#define COPY_UNINITIALIZED func_005E4D2C
#define INDEXED_LAST
#include "record_vector_insert.inc"
