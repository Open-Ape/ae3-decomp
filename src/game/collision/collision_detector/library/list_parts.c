/*
 * Small functions that the library's list of MeshPrim (MeshPrimList_insert) and the lists of a search in triangles call. The
 * compiler made them from inline functions.
 */
#include "common.h"

/* The fields of CollisionPrim (collision_detector.h). */
typedef struct {
    const void *vtable;
    s32 object, shape, attribute;
    u8 include, exclude;
} CollisionPrim;

extern u8 CollisionPrim_vtable[];     /* the table of virtual functions of CollisionPrim */
void free(void *memory);

/* The assignment of the base class: everything but the table of virtual functions. */
CollisionPrim *CollisionPrim_assign(CollisionPrim *self, const CollisionPrim *other)
{
    self->object = other->object;
    self->shape = other->shape;
    self->attribute = other->attribute;
    self->include = other->include;
    self->exclude = other->exclude;
    return self;
}

/* The constructor of the base class. */
void CollisionPrim_construct(CollisionPrim *self, s32 object, s32 shape, u8 uses, s32 attribute)
{
    self->vtable = CollisionPrim_vtable;
    self->object = object;
    self->shape = shape;
    self->attribute = attribute;
    self->include = uses;
    self->exclude = uses;
}

/* Frees the memory of a list, if it has room for anything. */
void NumberList_free(void *first, s32 capacity)
{
    if (capacity != 0)
        free(first);
}

void MeshPrimList_free(void *first, s32 capacity)
{
    if (capacity != 0)
        free(first);
}
