#include "record_iterator.h"

typedef record_range::Quadwords<3> Element;
#define VECTOR_INSERT BodySphere_insert
#define COPY_UNINITIALIZED BodySphere_copyRange
#define INDEXED_LAST
#include "record_vector_insert.inc"
