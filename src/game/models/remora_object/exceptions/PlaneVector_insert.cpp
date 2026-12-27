/*
 * std::vector<Plane>::_M_insert_aux for the planes of an occluder. It matches only with exceptions.
 */
#include "record_iterator.h"

typedef record_range::SingleQuadword Element;
#define VECTOR_INSERT PlaneVector_insert
#define COPY_UNINITIALIZED Plane_copyRange
#define INDEXED_LAST
#include "record_vector_insert.inc"
