/*
 * std::vector for lists of vectors (corners and normals of a search in triangles; the vehicles use them too): reserve and what
 * it calls.
 */
#include "common.h"

typedef struct {
    u128 quad;
} Vector;

typedef struct {
    Vector *first, *last, *limit;
} VectorList;

void *malloc(u32 size);
void *malloc_alloc_oom_malloc(u32 size);      /* what the library does when there is no memory */
void std_destroyPointers_Vector(Vector *first, Vector *last, s32);   /* the destructors: nothing */
void std_deallocate_Vector(Vector *first, s32 count);           /* frees */
Vector *VectorList_copyTo(Vector *first, Vector *last, Vector *to, s32 kind);
Vector *VectorList_allocateAndCopy(VectorList *self, u32 count, Vector *first, Vector *last);

/* std::uninitialized_copy. Returns the end of the copies. kind is an empty object of the library that chooses this version. */
Vector *VectorList_copyTo(Vector *first, Vector *last, Vector *to, s32 kind)
{
    while (first != last) {
        if (to)
            *to = *first;
        ++first;
        ++to;
    }
    return to;
}

/* Makes room for count vectors, if there is less. */
void VectorList_reserve(VectorList *self, u32 count)
{
    Vector *first = self->first;
    if ((u32)(self->limit - first) < count) {
        Vector *last = self->last;
        s32 used = last - first;
        Vector *memory = VectorList_allocateAndCopy(self, count, first, last);
        std_destroyPointers_Vector(self->first, self->last, 0);
        std_deallocate_Vector(self->first, self->limit - self->first);
        self->last = memory + used;
        self->first = memory;
        self->limit = memory + count;
    }
}

/* New memory for count vectors with a copy of those from first to last. */
Vector *VectorList_allocateAndCopy(VectorList *self, u32 count, Vector *first, Vector *last)
{
    Vector *memory;
    if (count != 0) {
        s32 size = count * sizeof(Vector);
        Vector *made = malloc(size);
        if (made == 0)
            made = malloc_alloc_oom_malloc(size);
        memory = made;
    } else {
        memory = 0;
    }
    VectorList_copyTo(first, last, memory, 0);
    return memory;
}
