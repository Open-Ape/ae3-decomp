#include "common.h"
#include "game/enemies/SkyGeneratorPathSource.h"

typedef float Vec __attribute__((vector_size(16)));

/* The node table supplies the two end points of the current segment. */
struct Node {
    u8 pad[0x30];
    s128 point;
};
struct NodePath {
    u8 pad[0x10];
    u8 data[0x86C];
    Node **nodes;
    u8 gap[4];
    s32 count;
    u8 pad888[0x118];
    s128 start, end;
};
extern "C" {
Vec SkyGenerator_getPathTangent(void *, s32);
s128 skyGenerator_turnToPathDirection(const s128 &, const s128 &);
void SkyGeneratorPathSource_runNodeCommands(SkyGeneratorPathSource *, Node *);
}

/* Advances the point index, updating rotations and commands when enabled, and returns zero if the index would pass the
 * last point. */
extern "C" s32 SkyGeneratorPathSource_next(SkyGeneratorPathSource *cursor)
{
    if (cursor->next >= 0) {
        ++cursor->next;
        NodePath *path = cursor->owner;
        if (cursor->next >= path->count) {
            cursor->next = path->count - 1;
            path->end = path->start = path->nodes[cursor->next]->point;
        } else {
            s128 nextOffset, nextPoint;
            struct { s128 point, offset; } pair;
            pair.point = path->nodes[cursor->next]->point;
            pair.offset = (s128)SkyGenerator_getPathTangent(path->data, cursor->next);
            s128 *arg = &pair.offset;
            /* matching device: form the offset address before reusing a0 for the point. */
            asm("" : "+r"(arg) : : "a0");
            path->start = skyGenerator_turnToPathDirection(pair.point, *arg);
            NodePath *nextPath = cursor->owner;
            nextPoint = nextPath->nodes[cursor->next + 1]->point;
            nextOffset = (s128)SkyGenerator_getPathTangent(nextPath->data, cursor->next + 1);
            nextPath->end = skyGenerator_turnToPathDirection(nextPoint, nextOffset);
        }
        SkyGeneratorPathSource_runNodeCommands(cursor, cursor->owner->nodes[cursor->next]);
    }
    if (++cursor->index >= cursor->owner->count) {
        cursor->index = cursor->owner->count - 1;
        return 0;
    }
    return 1;
}
