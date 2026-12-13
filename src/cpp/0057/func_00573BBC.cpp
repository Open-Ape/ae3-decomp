#include "record_iterator.h"

typedef record_range::Quadwords<3> Element;
#define VECTOR_INSERT func_00573BBC
#define COPY_UNINITIALIZED func_00573EA8
#define COPY_BACKWARD func_005740C4
#define RELEASE_STORAGE func_00572E68
#define INDEXED_LAST
#include "record_vector_insert.inc"
