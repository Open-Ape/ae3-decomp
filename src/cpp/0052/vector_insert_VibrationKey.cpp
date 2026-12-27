#include "record_iterator.h"

typedef record_range::TwoFloats Element;
#define VECTOR_INSERT vector_insert_VibrationKey
#define COPY_UNINITIALIZED vector_copy_VibrationKey
#define INDEXED_LAST
#include "record_vector_insert.inc"
