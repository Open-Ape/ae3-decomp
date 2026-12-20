#include "common.h"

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
struct Cursor {
    u8 pad[4];
    NodePath *path;
    s32 index, next;
};
extern "C" {
Vec func_00196B3C(void *, s32);
s128 func_00195F40(const s128 &, const s128 &);
void func_00196C6C(Cursor *, Node *);
}

extern "C" s32 func_00196F34(Cursor *cursor)
{
    if (cursor->next >= 0) {
        ++cursor->next;
        NodePath *path = cursor->path;
        if (cursor->next >= path->count) {
            cursor->next = path->count - 1;
            path->end = path->start = path->nodes[cursor->next]->point;
        } else {
            s128 nextOffset, nextPoint;
            struct { s128 point, offset; } pair;
            pair.point = path->nodes[cursor->next]->point;
            pair.offset = (s128)func_00196B3C(path->data, cursor->next);
            s128 *arg = &pair.offset;
            /* matching device: form the offset address before reusing a0 for the point. */
            asm("" : "+r"(arg) : : "a0");
            path->start = func_00195F40(pair.point, *arg);
            NodePath *nextPath = cursor->path;
            nextPoint = nextPath->nodes[cursor->next + 1]->point;
            nextOffset = (s128)func_00196B3C(nextPath->data, cursor->next + 1);
            nextPath->end = func_00195F40(nextPoint, nextOffset);
        }
        func_00196C6C(cursor, cursor->path->nodes[cursor->next]);
    }
    if (++cursor->index >= cursor->path->count) {
        cursor->index = cursor->path->count - 1;
        return 0;
    }
    return 1;
}
