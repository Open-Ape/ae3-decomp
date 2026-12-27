#include "record_iterator.h"

typedef record_range::Quadwords<5> Element;
#define VECTOR_INSERT vector_insert_LightParam
#define COPY_UNINITIALIZED vector_copy_LightParam
#define INDEXED_LAST
#include "record_vector_insert.inc"
