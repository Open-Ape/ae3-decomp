#include "record_iterator.h"

typedef record_range::Quadwords<1> Element;
#define VECTOR_INSERT vector_insert_ZonePoint
#define COPY_UNINITIALIZED vector_uninitializedCopy_ZonePoint
#define INDEXED_LAST
#include "record_vector_insert.inc"
