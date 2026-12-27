#include "record_iterator.h"

typedef record_range::SingleQuadword Element;
#define VECTOR_INSERT std_vector_Vector_insertAux
#define COPY_UNINITIALIZED std_uninitializedCopy_Vector
#define COPY_BACKWARD std_copyBackward_Vector
#include "record_vector_insert.inc"
