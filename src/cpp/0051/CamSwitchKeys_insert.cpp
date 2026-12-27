#include "record_iterator.h"

struct Element { int a, b; };

extern "C" void *MemoryManager_allocate(unsigned int, const char *, const char *);
extern "C" int MemoryManager_free(void *);
extern char D_006EC600[];
extern char D_006ECB10[];
#define GAME_ALLOCATOR
#define ALLOC_FILE D_006EC600
#define ALLOC_FUNCTION D_006ECB10
#define VECTOR_INSERT CamSwitchKeys_insert
#define COPY_UNINITIALIZED CamSwitchKeys_copyNew
#define INDEXED_LAST
#include "record_vector_insert.inc"
