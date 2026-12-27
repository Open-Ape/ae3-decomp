/*
 * Occluder::~Occluder(), the first of the two in the executable, with the destructors of its lists in place. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

typedef struct { u8 bytes[16]; } Plane;
typedef struct { u8 bytes[4]; } Edge;
typedef struct { Plane *first, *last, *limit; } PlaneList;
typedef struct { Edge *first, *last, *limit; } EdgeList;
typedef struct { PlaneList planes; EdgeList edges; } OccluderOutline;
typedef struct {
    u8 unknown_00[0x50];
    PlaneList planes;
    s32 unknown_5C[2];
    OccluderOutline *outline;
} Occluder;

void _ZdlPv(void *);
void free(void *);
void PlaneVector_free(void *);
void Plane_destructRange();

void Occluder_destruct_base(Occluder *self)
{
    /* matching device: the register of the loops. */
    register s32 at asm("t7");
    s32 plane;
    s32 memory, planes;
    OccluderOutline *outline = self->outline;

    if (outline != NULL) {
        s32 *edges = (s32 *)&outline->edges;
        at = (s32)outline->edges.first;
        /* matching device: keeps the variable in its register. */
        __asm__("" : "+r"(at));
        while (at != (s32)outline->edges.last)
            at += 4;
        memory = edges[0];
        if (((s32)(edges[2] - memory) >> 2) != 0)
            free((void *)memory);
        Plane_destructRange(outline->planes.first, outline->planes.last, 0);
        /* matching device: keeps the next call behind the one above. */
        __asm__ volatile("" : : "r"(outline));
        PlaneVector_free(outline);
        _ZdlPv(outline);
    }
    s32 *list = (s32 *)&self->planes;
    {
        /* matching device: the first pointer goes through the register of the first loop. */
        register s32 stage asm("t7") = (s32)self->planes.first;
        __asm__("" : "+r"(stage));
        plane = stage;
    }
    /* matching device: reads the list again behind this line. */
    __asm__ volatile("" : : : "memory");
    while (plane != (s32)self->planes.last)
        plane += 0x10;
    planes = list[0];
    if (((s32)(list[2] - planes) >> 4) != 0)
        free((void *)planes);
}
