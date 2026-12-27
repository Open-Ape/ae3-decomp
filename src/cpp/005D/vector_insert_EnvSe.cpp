#include "record_iterator.h"

typedef record_range::Quadwords<7> Element;
#define VECTOR_INSERT vector_insert_EnvSe
#define COPY_UNINITIALIZED vector_copy_EnvSe
#define INDEXED_LAST
#include "record_vector_insert.inc"
