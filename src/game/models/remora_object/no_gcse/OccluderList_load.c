/*
 * Makes the occluders of a stage from its file, the part "occ": 0x10 bytes with the count, then one after the other, each with
 * 0x50 bytes, its vertices (16 bytes each) and its faces (8 bytes each, filled up to an even number). The classes: include/game/models/remora_object.h.
 */
#include "common.h"

typedef struct { void **first, **last, **limit; } OccluderVector;
typedef struct { u8 unknown_00[0xC]; s32 count; } OccluderFile;
typedef struct { u8 unknown_00[0x20]; s32 vertexCount, faceCount; } OccluderData;

extern void *_Znwj(u32);
extern void Occluder_construct(void *, const u8 *);
extern void OccluderVector_insert(OccluderVector *, void **, void **);

void OccluderList_load(OccluderVector *self, const u8 *data)
{
    const u8 *at = data + 0x10;
    s32 i;

    for (i = 0; i < ((OccluderFile *)data)->count; i++) {
        void *made = _Znwj(0x70);
        Occluder_construct(made, at);
        void *occluder = made;
        void **last = self->last;
        if (last != self->limit) {
            if (last)
                *last = occluder;
            ++self->last;
        } else {
            OccluderVector_insert(self, last, &occluder);
        }
        s32 faceBytes = ((((OccluderData *)at)->faceCount + 1) & ~1) * 8;
        s32 vertexBytes = ((OccluderData *)at)->vertexCount * 16;
        const u8 *next = at + faceBytes;
        next += vertexBytes;
        at = next + 0x50;
    }
}
