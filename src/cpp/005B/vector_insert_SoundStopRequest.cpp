#include "record_iterator.h"

typedef record_range::Quadwords<5> Element;
#define VECTOR_INSERT vector_insert_SoundStopRequest
#define COPY_UNINITIALIZED vector_uninitializedCopy_SoundStopRequest
#define INDEXED_LAST
#include "record_vector_insert.inc"
