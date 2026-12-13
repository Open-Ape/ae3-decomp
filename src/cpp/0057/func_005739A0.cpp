#include "record_iterator.h"

typedef record_range::Quadwords<5> Element;
#define VECTOR_INSERT func_005739A0
#define COPY_UNINITIALIZED func_00573E18
#define COPY_BACKWARD func_00574068
#define RELEASE_STORAGE func_00572E48
#define INDEXED_LAST
#include "record_vector_insert.inc"
