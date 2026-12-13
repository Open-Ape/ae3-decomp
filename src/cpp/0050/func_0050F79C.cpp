#include "record_iterator.h"

typedef record_range::FloatAndQuadword Element;

extern "C" void *func_0036EDAC(unsigned int, const char *, const char *);
extern "C" int func_0036EDE8(void *);
extern char D_006EC600[];
extern char D_006ECA18[];
#define GAME_ALLOCATOR
#define ALLOC_FILE D_006EC600
#define ALLOC_FUNCTION D_006ECA18
#define VECTOR_INSERT func_0050F79C
#define COPY_UNINITIALIZED func_00510F9C
#define INDEXED_LAST
#include "record_vector_insert.inc"
