#include "record_iterator.h"

typedef record_range::Quadwords<6> Element;
#define VECTOR_INSERT vector_insert_SpringParam
#define COPY_UNINITIALIZED vector_copy_SpringParam
#define INDEXED_LAST
#include "record_vector_insert.inc"
