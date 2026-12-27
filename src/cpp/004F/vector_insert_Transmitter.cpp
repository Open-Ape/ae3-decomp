#include "record_iterator.h"

typedef record_range::Quadwords<7> Element;
#define VECTOR_INSERT vector_insert_Transmitter
#define COPY_UNINITIALIZED vector_copy_Transmitter
#define INDEXED_LAST
#include "record_vector_insert.inc"
