/*
 * The insertion into the list of area cameras (std::vector<AreaCamera>, ../../area_camera.cpp), which append calls when the
 * memory is full: twice as much is allocated and the areas move there. It needs the exceptions of C++, which the options of the
 * other files switch off.
 */
#include "game/types.h"
#include "record_iterator.h"

typedef record_range::Quadwords<16> Element;    /* AreaCamera: the vector only copies it */
#define VECTOR_INSERT areaCameras_insert
#define COPY_UNINITIALIZED areaCameras_copyNew
#include "record_vector_insert.inc"
