#include "record_iterator.h"

typedef record_range::Quadwords<7> Element;
#define VECTOR_INSERT func_004F1D08
#define COPY_UNINITIALIZED func_004F1FC0
#define INDEXED_LAST
#include "record_vector_insert.inc"
