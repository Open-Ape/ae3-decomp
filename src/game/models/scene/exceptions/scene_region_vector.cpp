/*
 * std::vector::insert for one light region, and std::uninitialized_copy for the elements that it moves to larger memory. A
 * region is a plain block of 0x80 bytes for them (Scene::LightManager::LightRegion in game/models/scene.h).
 */

#include "record_iterator.h"

typedef record_range::Quadwords<8> Element;
typedef record_range::Iterator<Element> Place;

extern "C" {
void *MemoryManager_allocate(unsigned int bytes, const char *className, const char *function);   /* memory of LMAlloc */
int MemoryManager_free(void *memory);                                                        /* gives it back */
}

/* std::uninitialized_copy */
extern "C" Place LightRegionVector_copyRange(Place first, Place last, Place to, record_range::NonTrivialCopy) throw()
{
    Element *next = to.base();
    for (; first != last; ++first, ++next)
        record_range::construct(next, *first);
    return Place(next);
}

/* What record_vector_insert.inc, the function for all vectors of this kind, needs to know. */
#define GAME_ALLOCATOR
#define ALLOC_FILE "LightManager"
#define ALLOC_FUNCTION "static T* LMAlloc<T>::allocate(unsigned int) [with T = Scene::LightManager::LightRegion]"
#define VECTOR_INSERT LightRegionVector_insertGrow
#define COPY_UNINITIALIZED LightRegionVector_copyRange
#define INDEXED_LAST
#include "record_vector_insert.inc"
