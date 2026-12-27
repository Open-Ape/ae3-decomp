#include "record_iterator.h"

typedef record_range::Quadwords<3> Element;
#define VECTOR_INSERT vector_insert_PathSequenceSpan
#define COPY_UNINITIALIZED vector_uninitializedCopy_PathSequenceSpan
#define COPY_BACKWARD vector_copyBackward_PathSequenceSpan
#define RELEASE_STORAGE vector_free_PathSequenceSpan
#define INDEXED_LAST
#include "record_vector_insert.inc"
