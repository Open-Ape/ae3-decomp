/*
 * The tree of boxes with which the collision detectors find quickly what can lie near a place (AABBTree). It is made new in
 * every frame: the boxes are entered one after the other, then AABBTreeImpl_build divides them in two halves again and again.
 * A search goes down from the root and leaves out every branch whose box it does not touch.
 *
 * In front of it stands something else, the beating value of enemies and weak points (Pulse).
 */
#include "game/collision/aabb_tree.h"
#include "game/collision/pulse.h"
#include "game/collision/geometry.h"
#include "game/camera/pad.h"

/* The buttons of the debug view that pad.h does not name. */
enum {
    PAD_SELECT = 0x01,
    PAD_UP = 0x04,
    PAD_DOWN = 0x08,
    PAD_LEFT = 0x10,
    PAD_RIGHT = 0x20
};

enum {
    FIRST_CAPACITY = 256,
    MAX_DEPTH = 16              /* branches below this depth are not divided any more */
};

void *operator new(unsigned int size);
void operator delete(void *memory) throw();
inline void *operator new(unsigned int, void *place) throw() { return place; }

extern "C" {
extern f32 game_pictureTime;                  /* seconds of one frame */
extern b8 aabbTree_isBrowsing;          /* the buttons move the selection of the debug view */
extern AABBTreeNode *aabbTree_selected; /* the node that the debug view shows in red */

void *MemoryManager_allocate(s32 size, const char *name, const char *function);  /* memory with a name, for the statistics */
void MemoryManager_free(void *memory);                                       /* frees it */

/* Tests of the library against a box around (0, 0, 0): a sphere, the way of a point, the way of a sphere. The w of a sphere
 * is its radius; the way is the second argument. The first one takes a way too, but does not look at it. */
s32 i3d_testBoxSphere(const simd::Vector *sphere, const simd::Vector *way, const simd::Vector *half);
s32 i3d_testBoxSegment(const simd::Vector *point, const simd::Vector *way, const simd::Vector *half);
s32 i3d_testBoxSphereAlongSegment(const simd::Vector *sphere, const simd::Vector *way, const simd::Vector *half);

void **AABBTreeNode_findAtPoint(AABBTreeNode *self, u128 point, void **found, void **foundEnd);
void **AABBTreeNode_findAtSphere(AABBTreeNode *self, u128 center, void **found, void **foundEnd, f32 radius);
void **AABBTreeNode_findOnLine(AABBTreeNode *self, u128 start, u128 end, void **found, void **foundEnd);
void **AABBTreeNode_findOnPath(AABBTreeNode *self, u128 start, u128 end, void **found, void **foundEnd, f32 radius);
bool AABBTreeNode_contains(const AABBTreeNode *self, u128 point);
bool AABBTreeNode_touchesSphere(const AABBTreeNode *self, u128 center, f32 radius);
bool AABBTreeNode_touchesLine(const AABBTreeNode *self, u128 start, u128 end);
bool AABBTreeNode_touchesPath(const AABBTreeNode *self, u128 start, u128 end, f32 radius);
s32 AABBTreeNode_getLongestAxis(AABBTreeNode *self);
void AABBTreeNode_enclose(AABBTreeNode *self, AABBTreeNode *boxes);
void AABBTreeNode_draw(AABBTreeNode *self, u128 color);

void AABBTreeImpl_construct(AABBTreeImpl *self);
void AABBTreeImpl_destruct(AABBTreeImpl *self);
void AABBTreeImpl_clear(AABBTreeImpl *self);
AABBTreeNode *AABBTreeImpl_add(AABBTreeImpl *self, const simd::Vector &center, const simd::Vector &half, void *item);
AABBTreeNode *AABBTreeImpl_addBranch(AABBTreeImpl *self);
void AABBTreeImpl_build(AABBTreeImpl *self);
void AABBTreeImpl_draw(AABBTreeImpl *self);
void AABBTreeImpl_divide(AABBTreeImpl *self, AABBTreeNode *branch, s32 depth, s32 axis, f32 middle);
void AABBTreeImpl_divideByTurns(AABBTreeImpl *, AABBTreeNode *branch, AABBTreeNode **below, AABBTreeNode **above);
void AABBTreeImpl_divideAt(AABBTreeImpl *, AABBTreeNode *branch, AABBTreeNode **below, AABBTreeNode **above, s32 axis,
                           f32 middle);

/* ---- The beating value ---- */

/* A beat: rises from 0 to 1 until the time top and falls back to 0 until the time end. All times in seconds. */
f32 pulseCurve(f32 top, f32 end, f32 time)
{
    f32 height;
    if (time < 0)
        return 0;
    if (time < top) {
        height = time / top;
        return height * height;
    }
    if (time < end) {
        height = 1.0f - (time - top) / (end - top);
        return height * height;
    }
    return 0;
}

void Pulse_construct(Pulse *self)
{
    self->state = PULSE_OFF;
    self->angle = 0;
    self->scale = 1.0f;
    self->beat = 0;
    self->time = 0;
}

void Pulse_stop(Pulse *self)
{
    self->state = PULSE_OFF;
}

/* Called when the enemy or the weak point is made or begins its work. */
void Pulse_start(Pulse *self)
{
    self->state = PULSE_BEATING;
}

/* Called when the owner was hit. */
void Pulse_onHit(Pulse *self)
{
    if (self->state != PULSE_OFF) {
        self->time = 0;
        self->state = PULSE_HIT;
    }
}

/* Calculates angle and scale for this frame. After a hit the fast turn waits for five frames. */
void Pulse_update(Pulse *self)
{
    f32 step = game_pictureTime;

    self->time += step;
    switch (self->state) {
    case PULSE_OFF:
        break;
    case PULSE_BEATING:
        if (self->time >= 1.0f)
            self->time -= 1.0f;
        self->angle += game_pictureTime * 2.0943949f;     /* a third of a turn in a second */
        self->beat = pulseCurve(0.25f, 0.75f, self->time);
        self->scale = self->beat * 0.5f + 1.0f;
        break;
    case PULSE_HIT:
        if (self->time > 0.083f) {
            self->angle += game_pictureTime * 37.699112f; /* six turns in a second */
            if (self->time > 1.5f) {
                self->state = PULSE_BEATING;
                self->time = 0.0f;
            }
        }
        self->beat = pulseCurve(0.05f, 0.333f, self->time);
        self->scale = self->beat + 1.0f;
        break;
    }
    if (self->angle < -3.1415927f)
        self->angle += 6.2831855f;
    if (self->angle > 3.1415927f)
        self->angle -= 6.2831855f;
}

/* ---- What the users call: AABBTree only holds the tree and hands the calls on ---- */

static inline void construct(AABBTree *self)
{
    AABBTreeImpl *impl = (AABBTreeImpl *)operator new(sizeof(AABBTreeImpl));
    AABBTreeImpl_construct(impl);
    self->impl = impl;
}

void AABBTree_construct_base(AABBTree *self)
{
    construct(self);
}

void AABBTree_construct(AABBTree *self)
{
    construct(self);
}

static inline void destruct(AABBTree *self)
{
    AABBTreeImpl *impl = self->impl;
    if (impl) {
        AABBTreeImpl_destruct(impl);
        operator delete(impl);
    }
}

void AABBTree_destruct_base(AABBTree *self)
{
    destruct(self);
}

void AABBTree_destruct(AABBTree *self)
{
    destruct(self);
}

void AABBTree_add(AABBTree *self, const simd::Vector *center, const simd::Vector *half, void *item)
{
    AABBTreeImpl_add(self->impl, *center, *half, item);
}

void AABBTree_build(AABBTree *self)
{
    AABBTreeImpl_build(self->impl);
}

void AABBTree_clear(AABBTree *self)
{
    AABBTreeImpl_clear(self->impl);
}

/* The boxes stay in memory until others are written over them. */
void AABBTreeImpl_clear(AABBTreeImpl *self)
{
    self->root = 0;
    self->count = 0;
}

void AABBTree_resize(AABBTree *self, s32 capacity)
{
    self->impl->resize(capacity);
}

}

/* Takes new memory for that many boxes, the branches included. Does not clear the tree: root and count stay as they were. */
void AABBTreeImpl::resize(u32 capacity)
{
    MemoryManager_free(nodes);
    this->capacity = capacity;
    nodes = (AABBTreeNode *)MemoryManager_allocate(capacity * sizeof(AABBTreeNode), "AABBTreeの配列", __PRETTY_FUNCTION__);
}

extern "C" {

void AABBTree_draw(AABBTree *self)
{
    AABBTreeImpl_draw(self->impl);
}

/* The four searches: each begins at the root, if there is one, and counts what the search has written to found. */
s32 AABBTree_findAtPoint(AABBTree *self, u128 point, void **found, s32 max)
{
    AABBTreeNode *root = self->impl->root;
    s32 count = 0;
    if (root)
        count = AABBTreeNode_findAtPoint(root, point, found, found + max) - found;
    return count;
}

s32 AABBTree_findAtSphere(AABBTree *self, u128 center, void **found, s32 max, f32 radius)
{
    AABBTreeNode *root = self->impl->root;
    s32 count = 0;
    if (root)
        count = AABBTreeNode_findAtSphere(root, center, found, found + max, radius) - found;
    return count;
}

s32 AABBTree_findOnLine(AABBTree *self, u128 start, u128 end, void **found, s32 max)
{
    AABBTreeNode *root = self->impl->root;
    s32 count = 0;
    if (root)
        count = AABBTreeNode_findOnLine(root, start, end, found, found + max) - found;
    return count;
}

s32 AABBTree_findOnPath(AABBTree *self, u128 start, u128 end, void **found, s32 max, f32 radius)
{
    AABBTreeNode *root = self->impl->root;
    s32 count = 0;
    if (root)
        count = AABBTreeNode_findOnPath(root, start, end, found, found + max, radius) - found;
    return count;
}

static inline bool misses(bool touched) { return !touched; }

/* ---- The searches in a node and in everything below it ---- */

/*
 * All four work in the same way. If the box of the node touches the place, its item is written to found, then the search
 * goes on below. They return the place behind the last item. When found is full, the rest is left out without a message.
 *
 * next only matters for a branch that was too deep to be divided: it still has its list of boxes. There a box that is not
 * touched ends the search, although boxes behind it in the list could be.
 */
void **AABBTreeNode_findAtPoint(AABBTreeNode *self, u128 point, void **found, void **foundEnd)
{
    if (found != foundEnd && !misses(AABBTreeNode_contains(self, point))) {
        if (self->item)
            *found++ = self->item;
        if (self->next)
            found = AABBTreeNode_findAtPoint(self->next, point, found, foundEnd);
        if (self->below)
            found = AABBTreeNode_findAtPoint(self->below, point, found, foundEnd);
        if (self->above)
            found = AABBTreeNode_findAtPoint(self->above, point, found, foundEnd);
    }
    return found;
}

void **AABBTreeNode_findAtSphere(AABBTreeNode *self, u128 center, void **found, void **foundEnd, f32 radius)
{
    if (found != foundEnd && !misses(AABBTreeNode_touchesSphere(self, center, radius))) {
        if (self->item)
            *found++ = self->item;
        if (self->next)
            found = AABBTreeNode_findAtSphere(self->next, center, found, foundEnd, radius);
        if (self->below)
            found = AABBTreeNode_findAtSphere(self->below, center, found, foundEnd, radius);
        if (self->above)
            found = AABBTreeNode_findAtSphere(self->above, center, found, foundEnd, radius);
    }
    return found;
}

void **AABBTreeNode_findOnLine(AABBTreeNode *self, u128 start, u128 end, void **found, void **foundEnd)
{
    if (found != foundEnd && !misses(AABBTreeNode_touchesLine(self, start, end))) {
        if (self->item)
            *found++ = self->item;
        if (self->next)
            found = AABBTreeNode_findOnLine(self->next, start, end, found, foundEnd);
        if (self->below)
            found = AABBTreeNode_findOnLine(self->below, start, end, found, foundEnd);
        if (self->above)
            found = AABBTreeNode_findOnLine(self->above, start, end, found, foundEnd);
    }
    return found;
}

void **AABBTreeNode_findOnPath(AABBTreeNode *self, u128 start, u128 end, void **found, void **foundEnd, f32 radius)
{
    if (found != foundEnd && !misses(AABBTreeNode_touchesPath(self, start, end, radius))) {
        if (self->item)
            *found++ = self->item;
        if (self->next)
            found = AABBTreeNode_findOnPath(self->next, start, end, found, foundEnd, radius);
        if (self->below)
            found = AABBTreeNode_findOnPath(self->below, start, end, found, foundEnd, radius);
        if (self->above)
            found = AABBTreeNode_findOnPath(self->above, start, end, found, foundEnd, radius);
    }
    return found;
}

/* ---- Does a box touch the place? ---- */

/*
 * The clip flags of |point - center| - half: bit 0 is set if the point is outside on the x axis, bit 2 for y, bit 4 for z.
 * matching device: the vector unit compares with 0; the compiler has nothing that waits for its flags as the original does.
 */
static inline u32 outsideFlags(const AABBTreeNode *box, u128 point)
{
    /* matching device: the flags stay in the register of the result. */
    register u32 flags asm("v0");
    asm volatile(
        "qmtc2.ni %2,$vf4\n\t"
        "lqc2 $vf3,0(%1)\n\t"
        "lqc2 $vf5,16(%1)\n\t"
        "vsub.xyz $vf1,$vf4,$vf3\n\t"
        "vsub.w $vf2,$vf2,$vf2\n\t"
        "vabs.xyz $vf1,$vf1\n\t"
        "vsub.xyz $vf1,$vf1,$vf5\n\t"
        "vclipw.xyz $vf1,$vf2w\n\t"
        "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"
        "cfc2.ni %0,$vi18"
        : "=r"(flags) : "r"(box), "r"(point)
        : "vf1", "vf2", "vf3", "vf4", "vf5", "memory");
    return flags;
}

static inline u128 sphereAt(Vec center, f32 radius)
{
    return withW((u128)center, radius);
}

static inline bool sphereTouches(u128 sphere, u128 boxHalf)
{
    struct { simd::Vector way, sphere, half; } test;    /* the way is not set */
    test.half = boxHalf;
    test.sphere = sphere;
    return i3d_testBoxSphere(&test.sphere, &test.way, &test.half) != 0;
}

static inline bool pointPasses(Vec start, Vec length, u128 boxHalf)
{
    simd::Vector point, way, half;
    point = start;
    way = length;
    half = boxHalf;
    return i3d_testBoxSegment(&point, &way, &half) != 0;
}

static inline bool spherePasses(u128 start, Vec length, u128 boxHalf)
{
    simd::Vector sphere, way, half;
    sphere = start;
    way = length;
    half = boxHalf;
    return i3d_testBoxSphereAlongSegment(&sphere, &way, &half) != 0;
}

bool AABBTreeNode_contains(const AABBTreeNode *self, u128 point)
{
    return (outsideFlags(self, point) & 0x15) == 0;
}

bool AABBTreeNode_touchesSphere(const AABBTreeNode *self, u128 center, f32 radius)
{
    return AABBTreeNode_contains(self, center)
        || sphereTouches(sphereAt(subtract((Vec)center, self->center), radius), self->half);
}

/* The line is touched if one of its ends lies in the box or if it goes through one of the sides. */
bool AABBTreeNode_touchesLine(const AABBTreeNode *self, u128 start, u128 end)
{
    return AABBTreeNode_contains(self, start) || AABBTreeNode_contains(self, end)
        || pointPasses(subtract((Vec)start, self->center), subtract((Vec)end, (Vec)start), self->half);
}

/* As AABBTreeNode_touchesLine, with a box that is larger by the radius on each side. */
bool AABBTreeNode_touchesPath(const AABBTreeNode *self, u128 start, u128 end, f32 radius)
{
    return AABBTreeNode_contains(self, start) || AABBTreeNode_contains(self, end)
        || spherePasses(sphereAt(subtract((Vec)start, self->center), radius), subtract((Vec)end, (Vec)start), self->half);
}

/* ---- The tree ---- */

static inline void constructImpl(AABBTreeImpl *self)
{
    self->root = 0;
    self->count = 0;
    self->nodes = 0;
    self->resize(FIRST_CAPACITY);
}

void AABBTreeImpl_construct_base(AABBTreeImpl *self)
{
    constructImpl(self);
}

void AABBTreeImpl_construct(AABBTreeImpl *self)
{
    constructImpl(self);
}

static inline void destructImpl(AABBTreeImpl *self)
{
    MemoryManager_free(self->nodes);
    self->root = 0;
    self->count = 0;
    self->nodes = 0;
}

void AABBTreeImpl_destruct_base(AABBTreeImpl *self)
{
    destructImpl(self);
}

void AABBTreeImpl_destruct(AABBTreeImpl *self)
{
    destructImpl(self);
}

/* Enters a box. The searches do not know it before the tree is built. */
AABBTreeNode *AABBTreeImpl_add(AABBTreeImpl *self, const simd::Vector &center, const simd::Vector &half, void *item)
{
    s32 index = self->count;
    AABBTreeNode *node = new (&self->nodes[index]) AABBTreeNode(center, half, item);
    self->count = index + 1;
    return node;
}

/* Takes the next free box for a branch. Its center and size are set by AABBTreeNode_enclose. */
AABBTreeNode *AABBTreeImpl_addBranch(AABBTreeImpl *self)
{
    s32 index = self->count;
    AABBTreeNode *node = new (&self->nodes[index]) AABBTreeNode();
    self->count = index + 1;
    return node;
}

/* On which axis a branch is divided: 0 is x, 1 is y, 2 is z. */
s32 AABBTreeNode_getLongestAxis(AABBTreeNode *self)
{
    simd::Vector &half = self->half;
    if (lane(half, 0) > lane(half, 1))
        return lane(half, 0) <= lane(half, 2) ? 2 : 0;
    return lane(half, 1) > lane(half, 2) ? 1 : 2;
}

/* Makes the tree from all boxes that were entered: hangs them into one list below the root and divides it. */
void AABBTreeImpl_build(AABBTreeImpl *self)
{
    switch (self->count) {
    case 0:
        self->root = 0;
        break;
    case 1:
        self->root = self->nodes;
        break;
    default:
        for (s32 i = 0; i < self->count - 1; i++)
            self->nodes[i].next = &self->nodes[i + 1];
        self->root = AABBTreeImpl_addBranch(self);
        AABBTreeNode_enclose(self->root, self->nodes);
        self->root->next = self->nodes;
        s32 axis = AABBTreeNode_getLongestAxis(self->root);
        AABBTreeImpl_divide(self, self->root, 0, axis, lane(self->root->center, axis));
        break;
    }
}

/* Makes two lists of the boxes of a branch. If all boxes lie on the same side of the middle, they are dealt out by turns. */
static inline void divideList(AABBTreeImpl *self, AABBTreeNode *branch, AABBTreeNode *&below, AABBTreeNode *&above, s32 axis,
                              f32 middle)
{
    AABBTreeImpl_divideAt(self, branch, &below, &above, axis, middle);
    if (!below || !above) {
        branch->next = below ? below : above;
        AABBTreeImpl_divideByTurns(self, branch, &below, &above);
    }
}

/*
 * Divides the list of a branch (at least two boxes) in two halves, at the middle of its longest axis. A half with one box is
 * that box; a half with more becomes a branch of its own and is divided in turn.
 */
void AABBTreeImpl_divide(AABBTreeImpl *self, AABBTreeNode *branch, s32 depth, s32 axis, f32 middle)
{
    s32 belowAxis = -1, aboveAxis = -1;     /* -1: this half is not divided */
    AABBTreeNode *first = branch->next;
    AABBTreeNode *second = first->next;
    if (second->next == 0) {
        branch->below = first;
        first->next = 0;
        branch->above = second;
        branch->next = 0;
        return;
    }

    AABBTreeNode *below, *above;
    divideList(self, branch, below, above, axis, middle);

    if (below == 0) {
        branch->below = 0;
    } else if (below->next == 0) {
        branch->below = below;
    } else {
        branch->below = AABBTreeImpl_addBranch(self);
        AABBTreeNode_enclose(branch->below, below);
        branch->below->next = below;
        belowAxis = AABBTreeNode_getLongestAxis(branch->below);
    }

    if (above == 0) {
        branch->above = 0;
    } else if (above->next == 0) {
        branch->above = above;
    } else {
        branch->above = AABBTreeImpl_addBranch(self);
        AABBTreeNode_enclose(branch->above, above);
        branch->above->next = above;
        aboveAxis = AABBTreeNode_getLongestAxis(branch->above);
    }

    if (depth < MAX_DEPTH) {
        if (belowAxis >= 0)
            AABBTreeImpl_divide(self, branch->below, depth + 1, belowAxis, lane(branch->below->center, belowAxis));
        if (aboveAxis >= 0)
            AABBTreeImpl_divide(self, branch->above, depth + 1, aboveAxis, lane(branch->above->center, aboveAxis));
    }
}

/* Deals the boxes of a branch out to two lists, the first one to above, the next one to below, and so on. */
void AABBTreeImpl_divideByTurns(AABBTreeImpl *, AABBTreeNode *branch, AABBTreeNode **below, AABBTreeNode **above)
{
    AABBTreeNode *node = branch->next;
    AABBTreeNode *belowList, *aboveList = 0;
    s32 toBelow = 0;
    belowList = 0;
    while (node) {
        AABBTreeNode *next = node->next;
        if (toBelow) {
            node->next = belowList;
            belowList = node;
        } else {
            node->next = aboveList;
            aboveList = node;
        }
        node = next;
        toBelow ^= 1;
    }
    *below = belowList;
    *above = aboveList;
    branch->next = 0;
}

/* Puts the boxes of a branch into two lists: those whose center lies below the middle on this axis, and the others. */
void AABBTreeImpl_divideAt(AABBTreeImpl *, AABBTreeNode *branch, AABBTreeNode **below, AABBTreeNode **above, s32 axis,
                           f32 middle)
{
    AABBTreeNode *belowList;
    AABBTreeNode *aboveList = 0;
    AABBTreeNode *node = branch->next;
    belowList = 0;
    while (node) {
        AABBTreeNode *next = node->next;
        if (lane(node->center, axis) < middle) {
            node->next = belowList;
            /* matching device: ends the life of node here, which gives the comparison above its registers. */
            asm("" : "+r"(node) : : "memory");
            belowList = node;
        } else {
            node->next = aboveList;
            aboveList = node;
        }
        node = next;
    }
    *below = belowList;
    *above = aboveList;
    branch->next = 0;
}

/* Makes the box so large that it just contains all boxes of a list (at least one). w is left without a meaning. */
void AABBTreeNode_enclose(AABBTreeNode *self, AABBTreeNode *boxes)
{
    enum { XYZ = 7 };       /* the lanes with which the vector unit calculates */
    u128 oneHalf = makeVec(0.5f, 0.5f, 0.5f, 0.0f);
    Vec center = boxes->center, half = boxes->half;
    /* matching device: the order of the declarations and the common scope choose the registers. */
    Vec high, low, upper, lower, size, sum;
    high = __builtin_mips5900_vadd(XYZ, center, half, high);
    low = __builtin_mips5900_vsub(XYZ, center, half, low);
    while ((boxes = boxes->next) != 0) {
        center = boxes->center;
        half = boxes->half;
        upper = __builtin_mips5900_vadd(XYZ, center, half, upper);
        lower = __builtin_mips5900_vsub(XYZ, center, half, lower);
        low = __builtin_mips5900_vmini(XYZ, low, lower, low);
        high = __builtin_mips5900_vmax(XYZ, high, upper, high);
    }
    sum = __builtin_mips5900_vadd(XYZ, high, low, sum);
    size = __builtin_mips5900_vsub(XYZ, high, low, size);
    Vec factor = (Vec)oneHalf;
    self->half = __builtin_mips5900_vmul(15, size, factor, size);
    self->center = __builtin_mips5900_vmul(15, sum, factor, sum);
}

/* ---- For debugging ---- */

static inline const PadInput &firstPad() { return pads_states.first; }

/*
 * Draws every box of the tree: the selected one red, the two halves below it blue, all others green. TRIANGLE switches the
 * walk through the tree with the first controller on and off: UP goes to the root, RIGHT to the half below, LEFT to the half
 * above and DOWN to the next box of the list. Where there is nothing the selection stays.
 */
void AABBTreeImpl_draw(AABBTreeImpl *self)
{
    PadInput pad = firstPad();
    if (pad.buttons.pressed & PAD_TRIANGLE)
        aabbTree_isBrowsing = !aabbTree_isBrowsing;
    AABBTreeNode *before = aabbTree_selected;
    if (!before) {
        aabbTree_selected = self->root;
    } else {
        if (aabbTree_isBrowsing) {
            if (pad.buttons.pressed & PAD_UP)
                aabbTree_selected = self->root;
            if (pad.buttons.pressed & PAD_RIGHT)
                aabbTree_selected = aabbTree_selected->below;
            if (pad.buttons.pressed & PAD_LEFT)
                aabbTree_selected = aabbTree_selected->above;
            if (pad.buttons.pressed & PAD_DOWN)
                aabbTree_selected = aabbTree_selected->next;
        }
        if (!aabbTree_selected)
            aabbTree_selected = before;
        s32 select = pad.buttons.pressed & PAD_SELECT;
        if (select) {
            /* Goes through all boxes and does nothing with them, in the original too. */
            for (u32 i = 0; i < (u32)self->count; i++)
                ;
        }
    }
    for (u32 i = 0; i < (u32)self->count; i++) {
        u128 color;
        if (aabbTree_selected == &self->nodes[i])
            color = makeVec(1.0f, 0.0f, 0.0f, 1.0f);
        else if (aabbTree_selected->below == &self->nodes[i] || aabbTree_selected->above == &self->nodes[i])
            color = makeVec(0.0f, 0.0f, 1.0f, 1.0f);
        else
            color = makeVec(0.0f, 1.0f, 0.0f, 1.0f);
        AABBTreeNode_draw(&self->nodes[i], color);
    }
}

/* Draws a box: a cube of size 1, stretched to the size of the box and moved to its center. */
void AABBTreeNode_draw(AABBTreeNode *self, u128 color)
{
    simd::Vector *half = &self->half;
    DbgDraw &draw = debugDraw();
    s32 z = 2;
    Matrix m = translation(self->center);
    lane(m.row[0], 0).set(lane(*half, 0) * 2.0f);
    lane(m.row[1], 1) = lane(*half, 1) * 2.0f;
    lane(m.row[2], z) = lane(*half, z) * 2.0f;
    DbgDraw_addBox(&draw, &m, color, 0);
}

}
