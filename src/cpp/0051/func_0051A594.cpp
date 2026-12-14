#include "record_iterator.h"

typedef record_range::Quadwords<8> Element;

extern "C" void *func_0036EDAC(unsigned int, const char *, const char *);
extern "C" int func_0036EDE8(void *);
extern char D_006EDCE8[];
extern char D_006EDC88[];
#define GAME_ALLOCATOR
#define ALLOC_FILE D_006EDCE8
#define ALLOC_FUNCTION D_006EDC88
#define VECTOR_INSERT func_0051A594
#define COPY_UNINITIALIZED func_0051BEFC
#define INDEXED_LAST
#include "record_vector_insert.inc"
