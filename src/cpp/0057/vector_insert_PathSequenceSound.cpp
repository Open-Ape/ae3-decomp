#include "record_iterator.h"

typedef record_range::Quadwords<3> Element;
#define VECTOR_INSERT vector_insert_PathSequenceSound
#define COPY_UNINITIALIZED vector_uninitializedCopy_PathSequenceSound
#define COPY_BACKWARD vector_copyBackward_PathSequenceSound
#define RELEASE_STORAGE vector_free_PathSequenceSound
#define INDEXED_LAST
#include "record_vector_insert.inc"
