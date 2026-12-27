#include "record_iterator.h"

typedef record_range::Quadwords<6> Element;
#define VECTOR_INSERT vector_insert_SubCameraEntityArea
#define COPY_UNINITIALIZED vector_copy_SubCameraEntityArea
#define COPY_BACKWARD vector_copyBackward_SubCameraEntityArea
#define INDEXED_LAST
#include "record_vector_insert.inc"
