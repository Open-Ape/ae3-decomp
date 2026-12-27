#include "record_iterator.h"

typedef record_range::TwoIntegers Element;
#define VECTOR_INSERT I3dJobList_insert
#define COPY_UNINITIALIZED I3dJobList_copy
#define INDEXED_LAST
#include "record_vector_insert.inc"
