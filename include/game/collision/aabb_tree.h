#ifndef GAME_COLLISION_AABB_TREE_H
#define GAME_COLLISION_AABB_TREE_H

/*
 * A tree of boxes for quick searches: which of the things that were entered can lie near this place? Each collision detector
 * has one. It is made new in every frame: AABBTree_clear, AABBTree_add for each shape, AABBTree_build; then it is asked.
 * The answers are candidates: their boxes touch the place, their shapes have to be tested.
 *
 * AABBTreeImpl and its method resize are original names, from the signature that is handed to the memory manager.
 */

#include "game/types.h"

/* A box, and for a branch the boxes below it. The box is given by its center and by half its size. 0x30 bytes. */
struct AABBTreeNode {
    simd::Vector center;
    simd::Vector half;
    void *item;                 /* 0x20: what was entered; 0 for a branch */
    AABBTreeNode *next;         /* 0x24: of a box: the next one in the list to which it belongs while the tree is built; of a
                                 * branch: the first box of its list, until it is divided */
    AABBTreeNode *below;        /* 0x28: the half with the smaller coordinates */
    AABBTreeNode *above;        /* 0x2C */

    AABBTreeNode() : item(0), next(0), below(0), above(0) {}
    AABBTreeNode(const simd::Vector &boxCenter, const simd::Vector &boxHalf, void *entered)
        : center(boxCenter), half(boxHalf), item(entered), next(0), below(0), above(0) {}
};

struct AABBTreeImpl {
    AABBTreeNode *root;         /* 0x00: 0 until the tree is built, and if nothing was entered */
    AABBTreeNode *nodes;        /* 0x04: the entered boxes first, then the branches */
    s32 count;                  /* 0x08: of both */
    s32 capacity;               /* 0x0C: nothing checks it. A tree of n boxes needs up to n - 1 branches */

    void resize(u32 capacity);
};

/* What the users hold. */
struct AABBTree {
    AABBTreeImpl *impl;
};

extern "C" {
void AABBTree_construct(AABBTree *self);        /* for 256 boxes */
void AABBTree_destruct(AABBTree *self);
void AABBTree_resize(AABBTree *self, s32 capacity);  /* boxes and branches; only while the tree is empty */
void AABBTree_clear(AABBTree *self);
void AABBTree_add(AABBTree *self, const simd::Vector *center, const simd::Vector *half, void *item);
void AABBTree_build(AABBTree *self);
void AABBTree_draw(AABBTree *self);             /* for debugging; the first controller walks through the tree */

/* These write what lies near a point, a sphere, the line between two points, or a sphere that moves from start to end, to
 * found, max pointers at most, and return their number. */
s32 AABBTree_findAtPoint(AABBTree *self, u128 point, void **found, s32 max);
s32 AABBTree_findAtSphere(AABBTree *self, u128 center, void **found, s32 max, f32 radius);
s32 AABBTree_findOnLine(AABBTree *self, u128 start, u128 end, void **found, s32 max);
s32 AABBTree_findOnPath(AABBTree *self, u128 start, u128 end, void **found, s32 max, f32 radius);
}

#endif
