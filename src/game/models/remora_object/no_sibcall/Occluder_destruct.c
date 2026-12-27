/*
 * Occluder::~Occluder(): deletes the outline and the planes. The faces and vertices belong to the file. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

typedef struct { u8 bytes[16]; } Plane;
typedef struct { Plane *first, *last, *limit; } PlaneList;
typedef struct { PlaneList planes; s32 edges[3]; } OccluderOutline;
typedef struct {
    u8 unknown_00[0x50];
    PlaneList planes;
    s32 unknown_5C[2];
    OccluderOutline *outline;
} Occluder;

void _ZdlPv(void *);
void PlaneVector_free(void *);
void PlaneArray_free(Plane *, s32);
void Plane_destructRange(Plane *, Plane *, s32);
void EdgeVector_destruct(void *);

void Occluder_destruct(Occluder *self)
{
    Plane *memory;
    OccluderOutline *outline = self->outline;

    if (outline != NULL) {
        EdgeVector_destruct(outline->edges);
        Plane *first = outline->planes.first;
        /* matching device: reads the first pointer before the second one. */
        __asm__("" : "+r"(first) : : "memory");
        Plane_destructRange(first, outline->planes.last, 0);
        PlaneVector_free(outline);
        _ZdlPv(outline);
    }
    Plane_destructRange(self->planes.first, self->planes.last, 0);
    memory = self->planes.first;
    PlaneArray_free(memory, self->planes.limit - memory);
}
