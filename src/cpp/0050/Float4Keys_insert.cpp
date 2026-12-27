#include "record_iterator.h"

typedef record_range::FloatAndQuadword Element;

extern "C" void *MemoryManager_allocate(unsigned int, const char *, const char *);
extern "C" int MemoryManager_free(void *);
extern char D_006EC600[];
extern char D_006ECA18[];
#define GAME_ALLOCATOR
#define ALLOC_FILE D_006EC600
#define ALLOC_FUNCTION D_006ECA18
#define VECTOR_INSERT Float4Keys_insert
#define COPY_UNINITIALIZED Float4Keys_copyNew
#define INDEXED_LAST
#include "record_vector_insert.inc"
