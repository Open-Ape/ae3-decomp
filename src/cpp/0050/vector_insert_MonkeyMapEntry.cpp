#include "record_iterator.h"

typedef record_range::Quadwords<3> Element;
#define VECTOR_INSERT vector_insert_MonkeyMapEntry
#define COPY_UNINITIALIZED vector_uninitializedCopy_MonkeyMapEntry
#define COPY_BACKWARD vector_copyBackward_MonkeyMapEntry
#define RELEASE_STORAGE vector_free_MonkeyMapEntry
#define INDEXED_LAST
#include "record_vector_insert.inc"
