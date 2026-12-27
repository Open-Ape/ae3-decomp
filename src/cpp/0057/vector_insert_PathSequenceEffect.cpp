#include "record_iterator.h"

typedef record_range::Quadwords<5> Element;
#define VECTOR_INSERT vector_insert_PathSequenceEffect
#define COPY_UNINITIALIZED vector_uninitializedCopy_PathSequenceEffect
#define COPY_BACKWARD vector_copyBackward_PathSequenceEffect
#define RELEASE_STORAGE vector_free_PathSequenceEffect
#define INDEXED_LAST
#include "record_vector_insert.inc"
