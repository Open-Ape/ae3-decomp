/*
 * The mesh of triangles on which monkeys and enemies walk (NavGraph), and its named parts (NavRange). What the classes are
 * for stands in the header. The file holds, in this order: marks and routes, a single triangle, ways over several triangles,
 * the graph with its loading and its drawings for debugging, and the ranges.
 */
#include "game/collision/nav_graph.h"
#include "game/collision/stage_object.h"
#include "game/collision/table_visitor.h"
#include "game/collision/geometry.h"
#include "game/entity.h"

void *operator new(unsigned int size);

/* In which plane NavTriangle_crossLines looks at two lines. */
enum Plane {
    PLANE_XY = 0,
    PLANE_XZ = 1,   /* the ground plan */
    PLANE_YZ = 2
};

/* The compiler converts a vector to 128 bits only as a variable. */
static inline u128 quad(Vec v) { return (u128)v; }

/* As scale. matching device: the result does not go through a variable of its own. */
static inline u128 scaled(Vec v, f32 factor)
{
    v = __builtin_mips5900_vmulf(15, v, factor, v);
    return (u128)v;
}

extern "C" {
void NavTriangle_initialize(NavTriangle *self, NavGraph *graph);
void NavTriangle_constructCorners(const NavTriangleData **data);
void NavTriangle_continueWalk(NavTriangle *self, NavWalk *walk, s32 enteredEdge, NavTriangle *first, bool *cameBack);
s32 NavTriangle_crossLines(NavTriangle *, simd::Vector *crossing, simd::Vector a, simd::Vector b, simd::Vector c,
                           simd::Vector d, s32 plane);
s32 NavRay_clip(NavRay *ray, u128 from, u128 to);
void NavGraph_unload(NavGraph *self);
const NavIndexList *NavTables_findCell(NavTables *self, simd::Vector point);

void *MemoryManager_allocate(s32 size, const char *name, const char *function);  /* memory with a name, for the statistics */
void MemoryManager_free(void *memory);                                       /* frees it */

bool NavTriangle_checkGround(NavTriangle *self, bool draw, u128 color);
Entity *getPlayer();

/* A line through many points, for debugging */
void DbgDraw_beginBatch(DbgDraw *);                                          /* begins it */
void DbgDraw_setBatchColor(DbgDraw *, u128 color);
void DbgDraw_drawBatchLine(DbgDraw *, u128 from, u128 to);                      /* a piece */
void DbgDraw_endBatch(DbgDraw *);                                          /* ends it */
void DbgDraw_setDepthTest(DbgDraw *, s32 on);                                  /* a switch, probably whether walls hide the lines */
}

/* What the ranges need: the list of the C++ library, the table by names and the objects that go through it. */
struct NavTriangleIterator {
    NavTriangleLink *node;
    NavTriangleIterator(NavTriangleLink *n) : node(n) {}
    NavTriangleIterator(const NavTriangleIterator &other) : node(other.node) {}
    bool operator!=(const NavTriangleIterator &other) const { return node != other.node; }
    NavTriangleIterator &operator++() { node = node->next; return *this; }
    NavTriangle *&operator*() const { return ((NavTriangleNode *)node)->triangle; }
};

struct NavRangeTable {      /* lists of names and ranges, by a checksum of the name */
    void *buckets;
};

/* A StageObjectVisitor (stage_object.h) that makes the ranges, written as a plain struct with its table. */
struct NavRangeLoader {
    const void *vtable;
    NavRangeTable *ranges;
    NavGraph *graph;
};

extern "C" {
extern NavRangeTable *navRanges;
extern const void *boss_PlaceVisitor_vtable[];                            /* the base class of all objects that go through a stage */
extern const void *NavRangeLoader_vtable[], *NavRangeVisitor_vtable[], *NavRangeDeleter_vtable[], *NameMapVisitor_vtable[];

NavTriangleNode *NavTriangleList_createNode(NavTriangleList *list, NavTriangle *const &triangle);
void NavTriangleList_remove(NavTriangleList *list, NavTriangle *const &triangle);
bool NavTriangleList_contains(NavTriangleList *list, NavTriangle *triangle);
NavTriangle *NavTriangleList_findNearest(NavTriangleList *list, u128 point);
void NavTriangleList_construct(NavTriangleList *list, const void *allocator);
void NavTriangleList_destruct(NavTriangleList *list);
void NavTriangleList_clear(NavTriangleList *list);
void NavTriangleList_freeNodes(NavTriangleNode *nodes, u32 count);
void *malloc(u32 size);
void free(void *memory);
void *malloc_alloc_oom_malloc(u32 size);                              /* tries again to get memory, or ends the program */
void *malloc_alloc_allocate(u32 size);                              /* both together */

void NameMap_construct(NavRangeTable *);                        /* makes an empty table */
void NameMap_destruct(NavRangeTable *);                        /* empties it */
void NameMap_add(NavRangeTable *, const simd::Octaword *name, NavRange *);    /* adds an entry */
NavRange *NameMap_find(NavRangeTable *, const simd::Octaword *name);           /* 0 if there is none */
void NameMap_forEach(NavRangeTable *, TableVisitor *);        /* shows all entries to the visitor */
void NameMapVisitor_destruct_base(TableVisitor *);
f32 atan2f(f32, f32);
}

static inline NavTriangleNode *allocateNode()
{
    void *node = malloc(sizeof(NavTriangleNode));
    if (!node)
        node = malloc_alloc_oom_malloc(sizeof(NavTriangleNode));
    return (NavTriangleNode *)node;
}

/* std::list::insert, as the library has it and with NavTriangleList_createNode. */
static inline NavTriangleIterator insertBefore(const NavTriangleIterator &place, NavTriangle *const &triangle)
{
    NavTriangleNode *node = (NavTriangleNode *)malloc_alloc_allocate(sizeof(NavTriangleNode));
    u32 value = (u32)&node->triangle;
    if (value)
        node->triangle = triangle;
    node->next = place.node;
    node->previous = place.node->previous;
    place.node->previous->next = node;
    place.node->previous = node;
    return NavTriangleIterator(node);
}

static inline NavTriangleIterator insertCreated(NavTriangleList *list, const NavTriangleIterator &place,
                                                NavTriangle *const &triangle)
{
    NavTriangleNode *node = NavTriangleList_createNode(list, triangle);
    node->next = place.node;
    node->previous = place.node->previous;
    place.node->previous->next = node;
    place.node->previous = node;
    return NavTriangleIterator(node);
}

/* Marks and routes ----------------------------------------------------------------------------------------------------- */

NavMark::NavMark()
{
    triangles = 0;
    all = 0;
    value = 0;
    search = 0;
}

NavMark::~NavMark()
{
}

/*
 * Clears the marks of all triangles, before a new search. Usually it only counts the search; when the counter of 32 bits is
 * back at 0, old marks could count again, and all are set to 0. May be called with the mark of any triangle.
 */
extern "C" void NavMark_clearAll(NavMark *self)
{
    if (self->all) {
        NavMark_clearAll(self->all);
        return;
    }
    if (++self->search == 0) {
        for (s32 i = 0; i < self->value; ++i)
            self->triangles[i].mark.value = 0;
    }
}

/* What the present search has written on this triangle, or 0. */
extern "C" s32 NavMark_get(NavMark *self)
{
    u32 search = self->all->search;
    if (self->search != search) {
        self->search = search;
        self->value = 0;
    }
    return self->value;
}

extern "C" void NavMark_set(NavMark *self, s32 value)
{
    self->value = value;
}

NavRoute::NavRoute(s32 count) : count(count), points(count)
{
}

NavRoute::~NavRoute()
{
    delete[] points.first;
}

extern "C" s32 NavRoute_getPointCount(NavRoute *self)
{
    return self->count;
}

extern "C" u128 NavRoute_getPoint(NavRoute *self, u32 index)
{
    return self->points.first[index].quad;
}

/* The way along all points, for the search of the shortest way. */
extern "C" f32 NavRoute_getLength(NavRoute *self)
{
    f32 sum = 0.0f;
    for (s32 i = 0; i < NavRoute_getPointCount(self) - 1; i++)
        sum += length(subtract((Vec)NavRoute_getPoint(self, i), (Vec)NavRoute_getPoint(self, i + 1)));
    return sum;
}

extern "C" void NavRoute_setPoint(NavRoute *self, u32 index, u128 point)
{
    self->points.first[index].quad = point;
}

/* A single triangle ---------------------------------------------------------------------------------------------------- */

/* Begins a triangle without links. NavGraph::load calls it for the triangles that it got as plain memory. */
extern "C" void NavTriangle_initialize(NavTriangle *self, NavGraph *graph)
{
    self->graph = graph;
    for (s32 i = 0; i < 3; i++) {
        self->routes[i] = 0;
        self->links[i] = 0;
    }
    self->mark.all = &graph->marks;
}

/* Nothing makes a triangle this way; load takes memory for all of them at once. */
NavTriangle::NavTriangle(NavGraph *graph)
{
    NavTriangle_constructCorners(&data);
    NavTriangle_initialize(this, graph);
}

NavTriangle::~NavTriangle()
{
    for (s32 i = 0; i < 3; i++)
        delete routes[i];
}

extern "C" s32 NavTriangle_getLinkCount(NavTriangle *self)
{
    return self->data->linkCount;
}

/* In the order of the file; the number of a link says nothing about the edge (see NavTriangle_getSharedEdge). */
extern "C" NavTriangle *NavTriangle_getNeighbour(NavTriangle *self, s32 link)
{
    if (link < self->data->linkCount)
        return NavGraph_getTriangle(self->graph, self->data->neighbour(link));
    return 0;
}

extern "C" s32 NavTriangle_getLinkKind(NavTriangle *self, s32 link)
{
    return self->data->linkKind(link);
}

extern "C" u128 NavTriangle_getCorner(NavTriangle *self, s32 corner)
{
    return self->corners[corner].quad;
}

extern "C" u128 NavTriangle_getCentre(NavTriangle *self)
{
    simd::Vector sum;
    sum = makeVec(0.0f, 0.0f, 0.0f, 0.0f);
    for (s32 i = 0; i < self->data->cornerCount; i++)
        sum = add(sum, self->corners[i]);
    sum = scaled(sum, 1.0f / self->data->cornerCount);
    return sum;
}

extern "C" NavRoute *NavTriangle_getRoute(NavTriangle *self, s32 link)
{
    return self->routes[link];
}

/* Nobody calls it. */
extern "C" const NavLinkData *NavTriangle_getLinkData(NavTriangle *self, s32 link)
{
    return self->links[link];
}

extern "C" const char *NavTriangle_getAreaName(NavTriangle *self)
{
    return self->area->text;
}

/* Whether two corners differ in any of their numbers, compared bit by bit. */
static inline s64 differ(u128 a, u128 b)
{
    u128 equal = (u128)__builtin_mips5900_pceqw((VecWords)a, (VecWords)b);
    u128 packed = (u128)__builtin_mips5900_ppach((VecHalves)(u128)0, (VecHalves)equal);
    u64 bits = packed;
    u64 inverse;
    /* matching device: invert the packed mask in one doubleword instruction. */
    asm("nor %0,$0,%1" : "=r"(inverse) : "r"(bits));
    s64 result = 0;
    if (inverse != 0) {
        result = 1;
        bits = 0; /* matching device: a dead store delays the conversion of this branch into a compare. */
    }
    return result;
}

/* Nobody calls it. Finds the corner that the neighbour does not have; the other two are the shared ones. */
extern "C" void NavTriangle_getSharedCorners(NavTriangle *self, s32 link, u128 *first, u128 *second)
{
    NavTriangle *other = NavTriangle_getNeighbour(self, link);
    u128 a = NavTriangle_getCorner(other, 0);
    u128 b = NavTriangle_getCorner(other, 1);
    u128 c = NavTriangle_getCorner(other, 2);
    u128 corner = NavTriangle_getCorner(self, 0);
    if (differ(corner, a) && differ(corner, b) && differ(corner, c)) {
        *first = NavTriangle_getCorner(self, 1);
        *second = NavTriangle_getCorner(self, 2);
        return;
    }
    corner = NavTriangle_getCorner(self, 1);
    if (differ(corner, a) && differ(corner, b) && differ(corner, c)) {
        *first = NavTriangle_getCorner(self, 0);
        *second = NavTriangle_getCorner(self, 2);
    } else {
        *first = NavTriangle_getCorner(self, 0);
        *second = NavTriangle_getCorner(self, 1);
    }
}

/* Also finds the corner that the neighbour does not have: the shared edge begins at the next one. */
extern "C" s32 NavTriangle_getSharedEdge(NavTriangle *self, s32 link)
{
    NavTriangle *other = NavTriangle_getNeighbour(self, link);
    if (!other)
        return -1;
    u128 a = NavTriangle_getCorner(other, 0);
    u128 b = NavTriangle_getCorner(other, 1);
    u128 c = NavTriangle_getCorner(other, 2);
    u128 corner = NavTriangle_getCorner(self, 0);
    if (differ(corner, a) && differ(corner, b) && differ(corner, c))
        return 1;
    corner = NavTriangle_getCorner(self, 1);
    if (differ(corner, a) && differ(corner, b) && differ(corner, c))
        return 2;
    return 0;
}

/* Ways over one triangle and over several ----------------------------------------------------------------------------- */

static inline bool isLess(f32 a, f32 b)
{
    return a < b;
}

/* The corners go round so that up x edge points into the triangle. */
extern "C" bool NavTriangle_contains(NavTriangle *self, u128 point, f32 margin)
{
    u128 corner = self->corners[self->data->cornerCount - 1].quad;
    for (s32 i = 0; i < self->data->cornerCount; i++) {
        u128 previous = corner;
        Vec up = upAxis();
        corner = self->corners[i].quad;
        Vec inward = cross(up, withY(subtract((Vec)corner, (Vec)previous), 0.0f));
        f32 limit = dot(inward, (Vec)previous) - margin;
        if (isLess(dot(inward, (Vec)point), limit))
            return false;
    }
    return true;
}

/* As subtract and scale, but the result does not begin as a copy of the first vector. */
static inline Vec difference(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vsub(15, a, b, d);
    return d;
}

static inline Vec times(Vec v, f32 factor)
{
    Vec d;
    d = __builtin_mips5900_vmulf(15, v, factor, d);
    return d;
}

/* As upAxis, but with the result in the same variable. */
static inline Vec upward()
{
    Vec up;
    up = __builtin_mips5900_vsub(13, vecUnit, vecUnit, up);
    up = __builtin_mips5900_vaddbc(2, vecUnit, vecUnit, 8, up);
    return up;
}

/* Shortens the distance that a way can go into its direction before it leaves the triangle over this edge. */
static inline f32 clipAtEdge(Vec from, Vec to, Vec start, Vec direction, f32 distance)
{
    Vec up = upward();
    Vec inward = cross(up, (Vec)Vector_withHeight(quad(difference(to, from)), 0.0f));
    f32 speed = Vector_dot(inward, direction);
    if (speed < 0.0f) {
        f32 crossing = Vector_dot(from, inward);
        crossing -= Vector_dot(inward, start);
        crossing /= speed;
        crossing = crossing >? 0.0f;
        return crossing <? distance;
    }
    return distance;
}

extern "C" Vec NavTriangle_clip(NavTriangle *self, Vec start, Vec end)
{
    Vec way = difference(end, start);
    f32 distance = length(way);
    Vec direction = times(way, 1.0f / distance);
    distance = clipAtEdge(self->corners[0], self->corners[1], start, direction, distance);
    distance = clipAtEdge(self->corners[1], self->corners[2], start, direction, distance);
    distance = clipAtEdge((Vec)self->corners[2].quad, (Vec)self->corners[0].quad, start, direction, distance);
    return add(start, times(direction, distance));
}

/* matching device: NavTriangle_clip for points of the class. */
simd::Vector clip(NavTriangle *self, simd::Vector start, simd::Vector end) asm("NavTriangle_clip");

/* Nobody calls it. The result of NavTriangle_clip is only moved if it is neither the start nor the end. */
extern "C" simd::Vector NavTriangle_clipInside(NavTriangle *self, simd::Vector start, simd::Vector end, f32 margin)
{
    simd::Vector stop;
    stop = clip(self, start, end);
    s32 moved = 0;
    if ((lane(stop, 0) != lane(start, 0) || lane(stop, 2) != lane(start, 2))
        && (lane(stop, 0) != lane(end, 0) || lane(stop, 2) != lane(end, 2)))
        moved = 1;
    if ((u8)moved) {
        u128 centre = NavTriangle_getCentre(self);
        Vec direction = normalized(difference(stop, (Vec)NavTriangle_getCentre(self)));
        u128 out = stop;
        u128 in = NavTriangle_getCentre(self);
        Vec way = difference((Vec)out, (Vec)in);
        f32 distance = __builtin_sqrtf(Vector_dot(way, way)) - margin;
        stop = add((Vec)centre, scale(direction, distance));
    }
    return stop;
}

/* Whether anything is left of the ray after cutting it at the three edges. */
struct Answer {
    bool yes;       /* matching device: in a struct the answer stays one byte until the caller tests it. */
};
static inline Answer crosses(NavTriangle *self, NavRay *ray)
{
    Answer result;
    result.yes = false;
    if (NavRay_clip(ray, self->corners[0], self->corners[1])
        && NavRay_clip(ray, self->corners[1], self->corners[2])
        && NavRay_clip(ray, self->corners[2], self->corners[0]))
        result.yes = true;
    return result;
}

/* A neighbour that the ray does not reach answers (0, 0, 0, 0), and the next one is tried. */
extern "C" u128 NavTriangle_followRay(NavTriangle *self, u128 point, u128 direction, f32 length, NavTriangle **last)
{
    NavRay ray;
    ray.origin = point;
    ray.direction = direction;
    ray.low = 0.0f;
    ray.high = length;
    bool inside = crosses(self, &ray).yes;
    if (inside) {
        u128 end = quad(add((Vec)point, scale((Vec)direction, ray.high)));
        f32 rest = length - ray.high;
        if (last)
            *last = self;
        if (rest > 0.0f) {
            for (s32 i = 0; i < NavTriangle_getLinkCount(self); i++) {
                if (NavTriangle_getLinkKind(self, i) == NAV_LINK_EDGE) {
                    u128 result = NavTriangle_followRay(NavTriangle_getNeighbour(self, i), end, direction, rest, last);
                    if (differ(result, 0))
                        return result;
                }
            }
        }
        return end;
    }
    return 0;
}

extern "C" u128 NavTriangle_walk(NavTriangle *self, u128 from, u128 to, NavTriangle **last, bool *cameBack)
{
    u8 outside = !NavTriangle_contains(self, from, 0.0f);
    u128 point;
    if (outside) {
        if (last)
            *last = 0;
        point = from;
    } else {
        NavWalk walk;
        walk.start = from;
        walk.end = to;
        walk.triangle = 0;
        NavTriangle_continueWalk(self, &walk, -1, self, cameBack);
        if (last)
            *last = walk.triangle;
        point = walk.point;
    }
    return point;
}

/* Whether the point is neither a nor b in the ground plan. */
static inline bool isBetween(u128 point, u128 a, u128 b)
{
    return !((getX(point) == getX(a) && getZ(point) == getZ(a)) || (getX(point) == getX(b) && getZ(point) == getZ(b)));
}

extern "C" u128 NavTriangle_walkInside(NavTriangle *self, u128 from, u128 to, f32 margin, NavTriangle **last)
{
    /* matching device: one struct for both results fixes their order on the stack. */
    struct {
        bool cameBack;
        NavTriangle *triangle;
    } found;
    found.triangle = 0;
    found.cameBack = false;
    u128 point = NavTriangle_walk(self, from, to, &found.triangle, &found.cameBack);
    u128 result = point;
    if (isBetween(point, from, to) && found.triangle) {
        u128 centre = NavTriangle_getCentre(found.triangle);
        Vec direction = normalized(subtract((Vec)point, (Vec)NavTriangle_getCentre(found.triangle)));
        Vec out = subtract((Vec)point, (Vec)NavTriangle_getCentre(found.triangle));
        Vec inside = scale(direction, __builtin_sqrtf(Vector_dot(out, out)) - margin);
        result = quad(__builtin_mips5900_vadd(15, (Vec)centre, inside, inside));
    }
    if (last)
        *last = found.triangle;
    return result;
}

/* The corner behind the last one is the first. */
static inline s32 nextCorner(s32 corner, u16 count)
{
    return corner + 1 == count ? 0 : corner + 1;
}

/* As target = value. matching device: copies the index first, which sets the order of the loads around the call. */
static inline void store(const Lane &target, f32 value)
{
    s32 index = target.index;
    target.vector->quad = simd_Vector_with(target.vector->quad, index, value);
}

/*
 * One step of a walk: looks for the edge over which the way leaves this triangle, and goes on in the neighbour that has the
 * same edge. `enteredEdge` is the edge over which it came in (-1 in the first triangle); it is not tried again. A way that
 * would lead back to the first triangle ends at once. Where an edge has no neighbour the walk ends on it, at the height of
 * the edge; if the way does not cross any edge, it ends in this triangle.
 */
extern "C" void NavTriangle_continueWalk(NavTriangle *self, NavWalk *walk, s32 enteredEdge, NavTriangle *first, bool *cameBack)
{
    s32 count;
    /* matching device: this branch is never taken and is removed; it only makes count look unset on entry, so the tests of
     * the loops stay signed. */
    s32 never = enteredEdge & 1;
    never >>= 1;
    if (never)
        walk->triangle = (NavTriangle *)count;

    simd::Vector crossing, a, b, c, d;
    simd::Vector *crossed = &crossing;

    for (s32 i = 0; i < (count = self->data->cornerCount); i++) {
        if (i == enteredEdge)
            continue;
        s32 next = nextCorner(i, count);
        a.quad = NavTriangle_getCorner(self, i);
        b.quad = NavTriangle_getCorner(self, next);
        if (!NavTriangle_crossLines(self, crossed, walk->start, walk->end, a, b, PLANE_XZ))
            continue;

        bool found = false;
        for (s32 link = 0; link < NavTriangle_getLinkCount(self); link++) {
            NavTriangle *other = NavTriangle_getNeighbour(self, link);
            if (other == first) {
                walk->triangle = 0;
                walk->point = walk->end;
                if (cameBack)
                    *cameBack = true;
                return;
            }
            for (s32 k = 0; k < (count = other->data->cornerCount); k++) {
                s32 l = nextCorner(k, count);
                c.quad = NavTriangle_getCorner(other, k);
                d.quad = NavTriangle_getCorner(other, l);
                if (lane(a, 0) == lane(c, 0) && lane(a, 2) == lane(c, 2) && lane(b, 0) == lane(d, 0) && lane(b, 2) == lane(d, 2))
                    found = true;
                else if (lane(a, 0) == lane(d, 0) && lane(a, 2) == lane(d, 2)
                         && lane(b, 0) == lane(c, 0) && lane(b, 2) == lane(c, 2))
                    found = true;
                if (found) {
                    NavTriangle_continueWalk(other, walk, k, first, cameBack);
                    return;
                }
            }
        }

        /* The height at the border: the edge crossed with an upright line through the point. The original takes the corner
         * behind the entered edge as the end of the edge, not the one behind this edge. */
        s32 end = enteredEdge == self->data->cornerCount ? 0 : enteredEdge + 1;
        a.quad = NavTriangle_getCorner(self, i);
        b.quad = NavTriangle_getCorner(self, end);
        walk->triangle = self;
        walk->point = crossing;
        c = crossing;
        d = crossing;
        if (lane(a, 1) > lane(b, 1)) {
            lane(c, 1).set(lane(a, 1) + 1.0f);
            lane(d, 1) = lane(b, 1) - 1.0f;
        } else {
            lane(c, 1) = lane(a, 1) - 1.0f;
            lane(d, 1) = lane(b, 1) + 1.0f;
        }
        if (NavTriangle_crossLines(self, crossed, a, b, c, d, PLANE_XY))
            store(lane(walk->point, 1), lane(crossing, 1).get());
        else if (NavTriangle_crossLines(self, crossed, a, b, c, d, PLANE_YZ))
            store(lane(walk->point, 1), lane(crossing, 1).get());
        return;
    }
    walk->triangle = self;
    walk->point = walk->end;
}

/* matching device: a Lane whose index is not constant, only for reading. */
struct Position {
    simd::Vector *const vector;
    s32 index;

    Position(simd::Vector *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        u128 shifted;
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->quad));
        f32 value;
        asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
        return value;
    }
};
static inline Position position(simd::Vector &positions, s32 line) { return Position(&positions, line); }

/* Whether a crossing lies outside of the line between two points, where 0 is its beginning and 1 its end. */
static inline bool isOutside(simd::Vector &positions, s32 line)
{
    if (position(positions, line) < 0.0f || position(positions, line) > 1.0f)
        return true;
    return false;
}

/*
 * Whether the line from a to b crosses the line from c to d, seen in one of the three planes (Plane). Then `crossing` gets the
 * two numbers of the point that lie in this plane, and the third one stays. Solves a + s (b - a) = c + t (d - c) with the
 * inverse of the 2 x 2 matrix.
 */
extern "C" s32 NavTriangle_crossLines(NavTriangle *, simd::Vector *crossing, simd::Vector a, simd::Vector b, simd::Vector c,
                                      simd::Vector d, s32 plane)
{
    Matrix m, inverse;
    f32 ax, ay, bx, by, cx, cy, dx, dy;
    switch (plane) {
    case PLANE_XY:
        ax = lane(a, 0); ay = lane(a, 1);
        bx = lane(b, 0); by = lane(b, 1);
        cx = lane(c, 0); cy = lane(c, 1);
        dx = lane(d, 0); dy = lane(d, 1);
        break;
    case PLANE_XZ:
    default:
        ax = lane(a, 0); ay = lane(a, 2);
        bx = lane(b, 0); by = lane(b, 2);
        cx = lane(c, 0); cy = lane(c, 2);
        dx = lane(d, 0); dy = lane(d, 2);
        break;
    case PLANE_YZ:
        ax = lane(a, 1); ay = lane(a, 2);
        bx = lane(b, 1); by = lane(b, 2);
        cx = lane(c, 1); cy = lane(c, 2);
        dx = lane(d, 1); dy = lane(d, 2);
        break;
    }

    simd::Vector right, positions;
    s32 result = 0;
    f32 wayX = bx - ax;
    f32 wayY = by - ay;
    lane(m.row[0], 0) = wayX;
    lane(m.row[0], 1) = cx - dx;
    lane(m.row[1], 0) = wayY;
    lane(m.row[1], 1) = cy - dy;
    lane(right, 0) = cx - ax;
    lane(right, 1) = cy - ay;

    f32 determinant = lane(m.row[0], 0) * lane(m.row[1], 1) - lane(m.row[0], 1) * lane(m.row[1], 0);
    if (determinant == 0.0f)
        return 0;
    lane(inverse.row[0], 0) = lane(m.row[1], 1) / determinant;
    /* matching device: the result is set here, so its 1 is also the index of the lanes below. */
    result = 1;
    lane(inverse.row[0], 1) = -lane(m.row[0], 1) / determinant;
    lane(inverse.row[1], 0) = -lane(m.row[1], 0) / determinant;
    lane(inverse.row[1], 1) = lane(m.row[0], 0) / determinant;

    lane(positions, 0) = lane(inverse.row[0], 0) * lane(right, 0) + lane(inverse.row[0], 1) * lane(right, 1);
    lane(positions, 1) = lane(inverse.row[1], 0) * lane(right, 0) + lane(inverse.row[1], 1) * lane(right, 1);
    if (isOutside(positions, 0))
        return 0;
    if (isOutside(positions, 1))
        return 0;

    switch (plane) {
    case PLANE_XY:
        lane(*crossing, 0) = ax + lane(positions, 0) * wayX;
        lane(*crossing, 1) = ay + lane(positions, 0) * wayY;
        break;
    case PLANE_XZ:
    default:
        lane(*crossing, 0) = ax + lane(positions, 0) * wayX;
        lane(*crossing, 2) = ay + lane(positions, 0) * wayY;
        break;
    case PLANE_YZ:
        lane(*crossing, 1) = ax + lane(positions, 0) * wayX;
        lane(*crossing, 2) = ay + lane(positions, 0) * wayY;
        break;
    }
    return result;
}

/* The graph ------------------------------------------------------------------------------------------------------------ */

NavGraph::NavGraph()
{
    tables = 0;
    triangles = 0;
    errorCount = -1;
    errors = 0;
}

NavGraph::~NavGraph()
{
    NavGraph_unload(this);
}

/*
 * Called with each .nav file of a stage while it is loaded. The file stays where it is; made new are the addresses of its
 * lists, a triangle with its corners for each entry, and the routes.
 */
void NavGraph::load(const void *data)
{
    const NavFile *file = (const NavFile *)data;
    if (!file)
        return;
    tables = new NavTables(file);
    triangles = (NavTriangle *)MemoryManager_allocate(file->triangleCount * sizeof(NavTriangle), "NavGraph::naviList",
                                             __PRETTY_FUNCTION__);
    for (s32 i = 0; i < file->triangleCount; i++)
        NavTriangle_initialize(&triangles[i], this);
    s32 count = file->triangleCount;
    triangleCount = count;
    marks.value = count;
    marks.triangles = triangles;
    for (s32 i = 0; i < file->triangleCount; i++) {
        const NavTriangleData *entry = &tables->triangles[i];
        triangles[i].data = entry;
        for (s32 j = 0; j < entry->cornerCount; j++) {
            const NavPoint *point = &tables->points[entry->corner(j)];
            /* matching device: pointer arithmetic lets the compiler step one address over all corners. */
            *((triangles + i)->corners + j) = makeVec(point->x, point->y, point->z, 1.0f);
        }
        if (entry->area != 0xFFFF)
            triangles[i].area = &tables->areaNames[entry->area];
        else
            triangles[i].area = 0;
        for (s32 j = 0; j < entry->linkCount; j++) {
            switch (entry->linkKind(j)) {
            case NAV_LINK_EDGE:
                break;
            case NAV_LINK_ROUTE: {
                const NavIndexList *list = (const NavIndexList *)&tables->routes[entry->linkIndices[j]];
                NavRoute *route = new NavRoute(list->count);
                triangles[i].routes[j] = route;
                for (s32 k = 0; k < list->count; k++) {
                    const NavPoint *point = &tables->points[list->at(k)];
                    NavRoute_setPoint(route, k, makeVec(point->x, point->y, point->z, 0.0f));
                }
                break;
            }
            case NAV_LINK_SPECIAL:
                triangles[i].links[j] = &tables->links[entry->linkIndices[j]];
                break;
            }
        }
    }
}

/* Frees what load has made; the file belongs to somebody else. */
extern "C" void NavGraph_unload(NavGraph *self)
{
    if (self->tables) {
        delete self->tables;
        self->tables = 0;
    }
    if (self->triangles) {
        for (s32 i = 0; i < self->triangleCount; i++)
            self->triangles[i].~NavTriangle();
        MemoryManager_free(self->triangles);
        self->triangles = 0;
    }
    if (self->errors) {
        MemoryManager_free(self->errors);
        self->errors = 0;
        self->errorCount = -1;
    }
}

extern "C" NavTriangle *NavGraph_getTriangle(NavGraph *self, u32 index)
{
    return self->triangles + index;
}

static inline simd::Vector asVector(u128 quad)
{
    simd::Vector v;
    v.quad = quad;
    return v;
}

/* matching device: cell->indices[i] in this form keeps the loop from stepping an address. */
static inline u16 triangleOf(const NavIndexList *cell, s32 i)
{
    const u16 *list = cell->indices;
    return list[i];
}

/* Whether the triangle lies below (or above) the point. */
static inline bool isInColumn(NavTriangle *triangle, u128 point)
{
    return NavTriangle_contains(triangle, point, 0.0f);
}

/*
 * The triangle on which a point stands. Called when a creature appears or has lost its triangle. Of several triangles one
 * above the other it is the one whose centre is nearest to the point.
 */
extern "C" NavTriangle *NavGraph_findTriangle(NavGraph *self, u128 point)
{
    NavTriangle *nearest = 0;
    f32 best = 3.4028235e38f;
    const NavIndexList *cell = NavTables_findCell(self->tables, asVector(point));
    for (s32 i = 0; i < cell->count; i++) {
        if (!isInColumn(self->triangles + triangleOf(cell, i), point))
            continue;
        if (nearest) {
            f32 distance = length(subtract((Vec)NavTriangle_getCentre(self->triangles + triangleOf(cell, i)), (Vec)point));
            if (distance < best) {
                best = distance;
                nearest = self->triangles + triangleOf(cell, i);
            }
        } else {
            nearest = self->triangles + triangleOf(cell, i);
            best = length(subtract((Vec)NavTriangle_getCentre(nearest), (Vec)point));
        }
    }
    return nearest;
}

/* For points outside of the mesh; goes through all triangles. */
extern "C" NavTriangle *NavGraph_findNearestTriangle(NavGraph *self, u128 point)
{
    NavTriangle *nearest = 0;
    f32 best = 3.4028235e38f;
    for (s32 i = 0; i < self->tables->grid->triangleCount; i++) {
        if (nearest) {
            f32 distance = length(subtract((Vec)NavTriangle_getCentre(self->triangles + i), (Vec)point));
            if (distance < best) {
                best = distance;
                nearest = self->triangles + i;
            }
        } else {
            nearest = self->triangles + i;
            best = length(subtract((Vec)NavTriangle_getCentre(nearest), (Vec)point));
        }
    }
    return nearest;
}

/* Drawings for debugging ----------------------------------------------------------------------------------------------- */

static inline s32 wrapped(s32 corner, u16 count)
{
    if (corner >= count)
        corner = 0;
    return corner;
}

/* The outline lies 1.25 above the corners, the filled triangle 1. */
extern "C" void NavTriangle_draw(NavTriangle *self, u128 color, s32 outline)
{
    DbgDraw &d = debugDraw();
    s32 count;
    /* matching device: never taken; makes count look unset, as in NavTriangle_continueWalk. */
    s32 never = outline & 1;
    never >>= 1;
    if (never)
        self->data = (const NavTriangleData *)count;

    simd::Vector a, b, c;
    DbgDraw *lines = &d;
    if (outline) {
        DbgDraw_beginBatch(&d);
        DbgDraw_setBatchColor(&d, color);
        for (s32 i = 0; i < (count = self->data->cornerCount); ++i) {
            s32 next = wrapped(i + 1, count);
            a.quad = NavTriangle_getCorner(self, i);
            b.quad = NavTriangle_getCorner(self, next);
            lane(a, 1) = lane(a, 1) + 1.0f + 0.25f;
            lane(b, 1) = lane(b, 1) + 1.0f + 0.25f;
            DbgDraw_drawBatchLine(lines, a, b);
        }
        DbgDraw_endBatch(lines);
    } else {
        a.quad = NavTriangle_getCorner(self, 0);
        b.quad = NavTriangle_getCorner(self, 1);
        c.quad = NavTriangle_getCorner(self, 2);
        lane(a, 1) = lane(a, 1) + 1.0f;
        lane(b, 1) = lane(b, 1) + 1.0f;
        lane(c, 1) = lane(c, 1) + 1.0f;
        u128 third = c;
        u128 second = b;
        u128 first = a;
        DbgDraw_addTriangle(&d, first, color, second, color, third, color, 1);
        /* The file could also have squares, but there is no room for a fourth corner. */
        if (self->data->cornerCount == 4) {
            a.quad = NavTriangle_getCorner(self, 0);
            b.quad = NavTriangle_getCorner(self, 3);
            c.quad = NavTriangle_getCorner(self, 2);
            lane(a, 1) = lane(a, 1) + 1.0f;
            lane(b, 1) = lane(b, 1) + 1.0f;
            lane(c, 1) = lane(c, 1) + 1.0f;
            u128 third = c;
            u128 second = b;
            u128 first = a;
            DbgDraw_addTriangle(&d, first, color, second, color, third, color, 1);
        }
    }
}

/* Nobody calls it. Draws the triangle below a point in one color and its neighbours in another. */
extern "C" void NavGraph_drawNeighbours(NavGraph *self, u128 point, u128 color, u128 neighbourColor)
{
    NavTriangle *triangle = NavGraph_findTriangle(self, point);
    if (!triangle) {
        triangle = NavGraph_findNearestTriangle(self, point);
        if (!triangle)
            return;
    }
    const NavTriangleData *data = triangle->data;
    NavTriangle *drawn = triangle;
    u128 present = color;
    for (s32 i = 0; i < data->linkCount + 1; i++) {
        NavTriangle_draw(drawn, present, 0);
        present = neighbourColor;
        drawn = NavTriangle_getNeighbour(triangle, i);
    }
}

/* matching device: points[index] with the offset in front. */
static inline const NavPoint &pointAt(const NavPoint *points, s32 index)
{
    return *(const NavPoint *)((index << 4) + (u32)points);
}

/* A point of the file, a little above the ground. */
static inline u128 raised(const NavPoint &point)
{
    return makeVec(point.x, point.y + 1.0f, point.z, 0.0f);
}

/*
 * Called in each picture while the setting my:show_navigation is on: for the graph of the monkeys if my:monkey_debug is on too,
 * for that of the enemies with my:enemy_debug. Draws the outlines of all triangles in black, and the routes in the given
 * color. The first color is not used.
 */
extern "C" void NavGraph_draw(NavGraph *self, u128, u128 routeColor)
{
    if (!self->triangles)
        return;
    DbgDraw &d = debugDraw();
    const NavFile *grid = self->tables->grid;
    for (s32 row = 0; row < grid->rows; ++row) {
        for (s32 column = 0; column < grid->columns; ++column) {
            const NavIndexList *cell = self->tables->cell(column, row);
            for (s32 i = 0; i < cell->count; ++i) {
                u128 black = makeVec(0.0f, 0.0f, 0.0f, 1.0f);
                NavTriangle_draw(self->triangles + triangleOf(cell, i), black, 1);
            }
        }
    }

    const u16 *route = self->tables->routes;
    const NavPoint *points = self->tables->points;
    for (s32 i = 0; i < grid->routeCount; ++i) {
        for (s32 j = 0; j < route[0] - 1; ++j) {
            const u16 *indices = route + 1;
            u128 from = raised(pointAt(points, indices[j]));
            u128 to = raised(pointAt(points, indices[j + 1]));
            DbgDraw_addLine(&d, from, routeColor, to, routeColor);
        }
        route = route + route[0] + 1;
    }
}

static inline bool hasError(NavTriangle *triangle)
{
    return !NavTriangle_checkGround(triangle, false, makeVec(1.0f, 0.0f, 0.0f, 0.5f));
}

/* Turns a switch of the drawings off as long as this object lives. */
struct DrawSwitchOff {
    DbgDraw &draw;
    DrawSwitchOff(DbgDraw &d) : draw(d) { DbgDraw_setDepthTest(&draw, 0); }
    ~DrawSwitchOff() { DbgDraw_setDepthTest(&draw, 1); }
};

/*
 * Called in each picture while the setting my:check_navigation is on, for the same graphs as NavGraph_draw. The first time it
 * looks for all triangles that do not lie on the ground (a triangle that lies in several cells of the grid counts several
 * times). It fills them with the first color. If the player stands on one of them, its faulty places are drawn in the second
 * color, otherwise those of all, one triangle in each picture.
 */
void NavGraph::dispErrNavigation(simd::Vector color, simd::Vector errorColor)
{
    if (!triangles)
        return;
    NavTriangle *triangle;
    if (errorCount == -1) {
        const NavFile *grid = tables->grid;
        s32 row, column;
        errorCount = 0;
        for (row = 0; row < grid->rows; ++row) {
            for (column = 0; column < grid->columns; ++column) {
                const NavIndexList *cell = tables->cell(column, row);
                for (s32 i = 0; i < cell->count; ++i) {
                    triangle = triangles + triangleOf(cell, i);
                    if (hasError(triangle))
                        ++errorCount;
                }
            }
        }
        if (errorCount > 0) {
            errors = (NavTriangle **)MemoryManager_allocate(errorCount * sizeof(NavTriangle *), "NavGraph::naviErrList",
                                                   __PRETTY_FUNCTION__);
            shownError = 0;
            for (row = 0; row < grid->rows; ++row) {
                for (column = 0; column < grid->columns; ++column) {
                    const NavIndexList *cell = tables->cell(column, row);
                    for (s32 i = 0; i < cell->count; ++i) {
                        triangle = triangles + triangleOf(cell, i);
                        if (hasError(triangle)) {
                            errors[shownError] = triangle;
                            ++shownError;
                        }
                    }
                }
            }
        }
    }
    if (errorCount > 0) {
        bool found = false;
        DbgDraw &d = debugDraw();
        NavTriangle *here = NavGraph_findTriangle(this, getPlayer()->position);
        for (s32 i = 0; i < errorCount; ++i) {
            NavTriangle_draw(errors[i], color, 0);
            triangle = errors[i];
            if (triangle == here) {
                NavTriangle_checkGround(triangle, true, errorColor);
                found = true;
            }
        }
        if (!found) {
            if (++shownError >= errorCount)
                shownError = 0;
            DrawSwitchOff off(d);
            triangle = errors[shownError];
            NavTriangle_checkGround(triangle, true, errorColor);
        }
    }
}

/* Called while a stage is loaded, before its .nav files. */
extern "C" void navGraphs_create()
{
    for (s32 i = 0; i < NAV_GRAPH_COUNT; i++)
        navGraphs[i] = new NavGraph;
}

/* Called at the end of a stage. */
extern "C" void navGraphs_delete()
{
    for (s32 i = 0; i < NAV_GRAPH_COUNT; i++) {
        delete navGraphs[i];
        navGraphs[i] = 0;
    }
}

/* Rays and boxes ------------------------------------------------------------------------------------------------------- */

static inline f32 absolute(f32 x)
{
    f32 result;
    /* matching device: the instruction itself; the compiler would load a constant or branch. */
    asm("abs.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

/* As subtract and cross. matching device: here the numbers stay in the integer registers in between. */
static inline u128 wayBetween(u128 from, u128 to)
{
    return (u128)__builtin_mips5900_vsub(15, (Vec)to, (Vec)from, (Vec)to);
}

f32 dotOfQuads(u128 a, u128 b) asm("Vector_dot");      /* the same function for numbers in the integer registers */

static inline u128 crossQuads(u128 a, u128 b)
{
    return (u128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

/*
 * Cuts a ray with the upright plane over an edge; the inner side is where up x edge points to. Returns whether
 * anything of the ray is left. A ray along the edge stays as it is and counts if it begins on the inner side.
 */
extern "C" s32 NavRay_clip(NavRay *ray, u128 from, u128 to)
{
    u128 up = quad(upward());
    u128 inward = crossQuads(up, withY(wayBetween(from, to), 0.0f));
    f32 speed = dotOfQuads(inward, ray->direction);

    if (absolute(speed) < 0.000001f) {
        f32 edge = dotOfQuads(inward, from);
        return edge <= dotOfQuads(inward, ray->origin);
    }

    f32 edge = dotOfQuads(inward, from);
    f32 crossing = (edge - dotOfQuads(inward, ray->origin)) / speed;
    if (speed > 0.0f)
        ray->low = ray->low >? crossing;
    else
        ray->high = ray->high <? crossing;
    return ray->low < ray->high;
}

/* As target = value for a vector that is in a register already. */
static inline void storeInto(const Lane &target, u128 vector, f32 value)
{
    target.vector->quad = simd_Vector_with(vector, target.index, value);
}

/* A matrix as plain numbers, without the empty constructor of Matrix. */
struct Rows {
    Vec row[4];
};

static inline Vec transform(const Rows &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, m.row[0]);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, m.row[3], v, 8, r);
}

/* The length of the point along an axis of the box. */
static inline f32 along(Vec point, Vec axis)
{
    return dot(point, normalized(axis));
}

/* Moves a point outside of one pair of sides onto the side, and adds the square of the way. */
static inline __attribute__((always_inline)) void moveInside(simd::Vector &point, simd::Vector &size, s32 axis, f32 &total)
{
    if (lane(point, axis) < -lane(size, axis)) {
        f32 way = lane(point, axis) + lane(size, axis);
        total += way * way;
        lane(point, axis) = -lane(size, axis);
    } else if (lane(point, axis) > lane(size, axis)) {
        f32 way = lane(point, axis) - lane(size, axis);
        total += way * way;
        lane(point, axis) = lane(size, axis);
    }
}

/*
 * Turns the point into the directions of the box, measures it along the three axes and moves it onto the sides that it lies
 * outside of. `size` is the distance from the centre to the sides, `rotation` a quaternion. Only used for the boxes of ranges.
 */
extern "C" f32 squaredDistanceToBox(u128 centre, simd::Vector size, u128 rotation, u128 point, simd::Vector *nearest)
{
    Rows box, turn, back;
    simd::Vector inside;
    /* matching device: the fourth number of the point stays what was in memory. */
    asm("" : "=m"(inside.quad));
    Matrix_construct(&turn);
    box = *(const Rows *)Matrix_fromQuaternion((Matrix *)&turn, rotation);
    Matrix_construct(&back);
    const Rows *inverse = (const Rows *)Matrix_invert((Matrix *)&back, (const Matrix *)&box);
    turn.row[0] = inverse->row[0];
    turn.row[1] = inverse->row[1];
    turn.row[2] = inverse->row[2];
    turn.row[3] = inverse->row[3];
    Vec way = subtract((Vec)point, (Vec)centre);
    Vec local = transform(turn, way);
    /* matching device: the numbers of the lanes exist before the first length. */
    s32 y = 1;
    s32 shift = 16;     /* matching device: not used, but it moves the others */
    s32 z = 2;
    lane(inside, 0).set(along(local, (Vec)makeVec(lane(size, 0), 0.0f, 0.0f, 0.0f)));
    lane(inside, y) = along(local, (Vec)makeVec(0.0f, lane(size, y), 0.0f, 0.0f));
    lane(inside, z) = along(local, (Vec)makeVec(0.0f, 0.0f, lane(size, z), 0.0f));
    f32 total = 0.0f;
    /* The same as moveInside for the first axis. */
    u128 before = inside;
    bool below = isLess(lane(inside, 0), -lane(size, 0));
    /* matching device: hold the point across the first test, so that its copy stays in the register of the argument. */
    asm("" : "+r"(before));
    if (below) {
        f32 out = lane(inside, 0) + lane(size, 0);
        total = out * out;
        storeInto(lane(inside, 0), before, -lane(size, 0));
    } else if (lane(inside, 0) > lane(size, 0)) {
        f32 out = lane(inside, 0) - lane(size, 0);
        total = out * out;
        lane(inside, 0) = lane(size, 0);
    }
    moveInside(inside, size, 1, total);
    moveInside(inside, size, 2, total);
    if (nearest) {
        Vec turned = transform(box, inside);
        *nearest = add(turned, (Vec)centre);
    }
    return total;
}

/* Ranges --------------------------------------------------------------------------------------------------------------- */

/* The constructor stands twice in the program: first with the constructor of the list written out, then with a call of it. */
extern "C" void NavRange_construct_base(NavRange *self, NavGraph *graph)
{
    self->graph = graph;
    NavTriangleList *list = (NavTriangleList *)operator new(sizeof(NavTriangleList));
    u8 allocator[0x10];
    NavTriangleNode *end = allocateNode();
    self->triangles = list;
    list->end = end;
    end->next = end;
    end->previous = end;
}

extern "C" void NavRange_construct(NavRange *self, NavGraph *graph)
{
    u8 allocator[0x10];
    self->graph = graph;
    NavTriangleList *list = (NavTriangleList *)operator new(sizeof(NavTriangleList));
    NavTriangleList_construct(list, allocator);
    self->triangles = list;
}

NavRange::~NavRange()
{
    delete triangles;
}

/*
 * Adds all triangles whose centre lies in a box. Called while the stage is loaded, for each box that bears the name of the
 * range.
 */
extern "C" void NavRange_addBox(NavRange *self, u128 centre, simd::Vector size, u128 rotation)
{
    for (s32 i = 0; i < self->graph->triangleCount; ++i) {
        NavTriangle *triangle = NavGraph_getTriangle(self->graph, i);
        if (squaredDistanceToBox(centre, size, rotation, NavTriangle_getCentre(triangle), 0) == 0.0f) {
            NavTriangleList *list = self->triangles;
            NavTriangle *value = triangle;
            /* matching device: the value lies in memory during the search. */
            asm("" : "+m"(value));
            if (!NavTriangleList_contains(list, triangle))
                insertBefore(NavTriangleIterator(list->end), value);
        }
    }
}

/* Nobody calls it. */
extern "C" void NavRange_remove(NavRange *self, NavTriangle *triangle)
{
    /* matching device: keep the argument in t7 until its copy in memory is made. */
    register NavTriangle *argument asm("t7") = triangle;
    asm("" : "+r"(argument) : : "memory");
    NavTriangle *value = argument;
    NavTriangleList_remove(self->triangles, value);
}

/* Nobody calls it. Puts the triangle at the end of the list, unless it is there already. */
extern "C" void NavRange_add(NavRange *self, NavTriangle *triangle)
{
    NavTriangleList *list = self->triangles;
    if (!NavTriangleList_contains(list, triangle))
        insertCreated(list, NavTriangleIterator(list->end), triangle);
}

extern "C" bool NavRange_contains(NavRange *self, NavTriangle *triangle)
{
    return NavTriangleList_contains(self->triangles, triangle);
}

/* Where a creature outside of its range has to go. */
extern "C" NavTriangle *NavRange_findNearest(NavRange *self, u128 point)
{
    return NavTriangleList_findNearest(self->triangles, point);
}

/* Called while a stage is loaded, after the graphs: goes through the objects of the stage and makes the ranges (of the graph of
 * the monkeys) from those with the name navrange. */
extern "C" void navRanges_load(NavGraph *graph, StageLayout *layout)
{
    NavRangeLoader loader;
    NavRangeTable *table = (NavRangeTable *)operator new(sizeof(NavRangeTable));
    NameMap_construct(table);
    navRanges = table;
    loader.vtable = NavRangeLoader_vtable;
    loader.ranges = table;
    loader.graph = graph;
    PlaceholderTable_visit(layout, (StageObjectVisitor *)&loader);
}

/* Called at the end of a stage, before the graphs are deleted. */
extern "C" void navRanges_delete()
{
    TableVisitor visitor;
    visitor.vtable = NavRangeDeleter_vtable;
    NameMap_forEach(navRanges, &visitor);
    NavRangeTable *table = navRanges;
    if (table) {
        NameMap_destruct(table);
        operator delete(table);
    }
    navRanges = 0;
    visitor.vtable = NavRangeVisitor_vtable;
    NameMapVisitor_destruct_base(&visitor);
}

static inline NavRange *find(NavRangeTable *table, const simd::Octaword &name)
{
    NavRange *range = NameMap_find(table, &name);
    return range;
}

/* A new monkey asks with its own name, with which its settings begin: a range belongs to the monkeys of this name. */
extern "C" NavRange *navRange_find(const simd::Octaword *name)
{
    return find(navRanges, *name);
}

/* Nobody calls it. The direction from (x2, z2) to (x1, z1), in radians. */
extern "C" f32 navGraph_getHeading(f32 x1, f32 z1, f32 x2, f32 z2)
{
    return atan2f(x1 - x2, z1 - z2);
}

/* Inline functions of the file ----------------------------------------------------------------------------------------- */

extern "C" {

/* The corners of a new triangle; vectors have an empty constructor, of which only the loop is left. */
void NavTriangle_constructCorners(const NavTriangleData **)
{
    s32 i = 2;
    while (i--) {
    }
}

/* The triangles near a point: those of the cell of the grid in which it lies, or of the nearest cell at the border. */
const NavIndexList *NavTables_findCell(NavTables *self, simd::Vector point)
{
    const NavFile *grid = self->grid;
    s32 column = (s32)((lane(point, 0) - grid->left) / grid->cellWidth);
    s32 row = (s32)((lane(point, 2) - grid->back) / grid->cellDepth);
    if (column < 0)
        column = 0;
    if (column >= grid->columns)
        column = grid->columns - 1;
    if (row < 0)
        row = 0;
    if (row >= grid->rows)
        row = grid->rows - 1;
    return (const NavIndexList *)(self->cellLists + grid->cells[column + row * grid->columns]);
}

}

/* std::list::remove: frees all nodes with this triangle. The iterators are objects with a copy constructor, as there. */
static inline NavTriangleIterator erase(NavTriangleIterator place)
{
    NavTriangleLink *next = place.node->next;
    NavTriangleLink *previous = place.node->previous;
    NavTriangleNode *node = (NavTriangleNode *)place.node;
    previous->next = next;
    next->previous = previous;
    NavTriangleList_freeNodes(node, 1);
    return NavTriangleIterator(next);
}

extern "C" void NavTriangleList_remove(NavTriangleList *list, NavTriangle *const &triangle)
{
    NavTriangleIterator place = NavTriangleIterator(list->end->next);
    NavTriangleIterator end = NavTriangleIterator(list->end);
    while (place != end) {
        NavTriangleIterator next = place;
        ++next;
        if (*place == triangle)
            erase(place);
        place = next;
    }
}

extern "C" {

void NameMapVisitor_destruct_base(TableVisitor *self)
{
    self->vtable = NameMapVisitor_vtable;
}

}

/* matching device: an iterator that takes 16 bytes on the stack. */
struct WideIterator {
    NavTriangleLink *node;
    u8 unused[12];

    explicit WideIterator(NavTriangleLink *n) : node(n) {}
    bool operator!=(const WideIterator &other) const { return node != other.node; }
    WideIterator &operator++() { node = node->next; return *this; }
    NavTriangle *operator*() const { return ((NavTriangleNode *)node)->triangle; }
};

extern "C" {

bool NavTriangleList_contains(NavTriangleList *list, NavTriangle *triangle)
{
    for (WideIterator place(list->end->next); place != WideIterator(list->end); ++place) {
        if (*place == triangle)
            return true;
    }
    return false;
}

/* The triangle with the nearest centre; 0 if the list is empty. */
NavTriangle *NavTriangleList_findNearest(NavTriangleList *list, u128 point)
{
    NavTriangle *nearest = 0;
    f32 best = 3.4028235e38f;
    NavTriangleLink *first = list->end->next;
    NavTriangleIterator place(first);
    for (NavTriangleLink *node = first; place.node != list->end; ) {
        Vec centre = (Vec)NavTriangle_getCentre(((NavTriangleNode *)node)->triangle);
        f32 distance = length(__builtin_mips5900_vsub(15, (Vec)point, centre, centre));
        if (distance < best) {
            best = distance;
            nearest = *place;
        }
        NavTriangleLink *next = place.node->next;
        place.node = next;
        node = next;
    }
    return nearest;
}

void NavTriangleList_construct(NavTriangleList *list, const void *)
{
    NavTriangleNode *end = allocateNode();
    list->end = end;
    end->next = end;
    end->previous = end;
}

void NavTriangleList_destruct(NavTriangleList *list)
{
    NavTriangleList_clear(list);
    free(list->end);
}

void NavTriangleList_freeNodes(NavTriangleNode *nodes, u32 count)
{
    if (count)
        free(nodes);
}

NavTriangleNode *NavTriangleList_createNode(NavTriangleList *, NavTriangle *const &triangle)
{
    NavTriangleNode *node = allocateNode();
    NavTriangle **value = &node->triangle;
    if (value)
        *value = triangle;
    return node;
}

/* NavRangeDeleter: what navRanges_delete does with each range. NavRangeVisitor is the class between it and TableVisitor. */

void NavRangeVisitor_delete(TableVisitor *self)
{
    self->vtable = NameMapVisitor_vtable;
    operator delete(self);
}

void NavRangeVisitor_destruct(TableVisitor *self)
{
    self->vtable = NameMapVisitor_vtable;
}

void NavRangeDeleter_delete(TableVisitor *self)
{
    self->vtable = NameMapVisitor_vtable;
    operator delete(self);
}

void NavRangeDeleter_destruct(TableVisitor *self)
{
    self->vtable = NameMapVisitor_vtable;
}

void NavRangeDeleter_visit(TableVisitor *, const simd::Octaword *, NavRange *range)
{
    delete range;
}

/* NavRangeLoader: what navRanges_load does with each object of the stage. */

void NavRangeLoader_delete(NavRangeLoader *self)
{
    self->vtable = boss_PlaceVisitor_vtable;
    operator delete(self);
}

void NavRangeLoader_destruct(NavRangeLoader *self)
{
    self->vtable = boss_PlaceVisitor_vtable;
}

}

static inline u128 bytesOfZero(u128 name)
{
    u128 result;
    /* matching device: compares the bytes with the register that is always zero. */
    asm("pceqb %0,%1,$0" : "=r"(result) : "r"(name));
    return result;
}

static inline s32 sameText(u128 a, u128 b)
{
    /* matching device: the four instructions of the comparison in the register of the mask. */
    register s32 same asm("t7");
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(a), "r"(b));
    return same;
}

/*
 * An object whose name begins with "navrange" is a box. All triangles in it are added to each of the ranges that it names; a
 * range is made when its name appears for the first time.
 */
extern "C" void NavRangeLoader_visit(NavRangeLoader *self, StageObject *object)
{
    static const ShortName text = {"navrange"};
    /* matching device: keeps the text in t7 through both comparisons of its bytes. */
    register u128 begin asm("t7") = text;
    asm("" : "+r"(begin));
    u128 name = object->name.lo;
    u128 mask = bytesOfZero(bytesOfZero(begin));
    /* matching device: the name gets a register of its own. */
    asm("" : "+r"(name));
    if (sameText((u128)__builtin_mips5900_pand((VecPairs)name, (VecPairs)mask), begin) && object->valueCount > 0) {
        s32 i = 0;
        /* matching device: the address of the object is saved before the index begins. */
        while (0) {}
        do {
            s32 present = i++;
            NavRange *range = NameMap_find(self->ranges, &object->values[present]);
            if (!range) {
                NavRange *created = (NavRange *)operator new(sizeof(NavRange));
                NavRange_construct(created, self->graph);
                range = created;
                NameMap_add(self->ranges, &object->values[present], range);
            }
            u128 rotation = object->rotation;
            simd::Vector size = object->size;
            u128 centre = object->center;
            NavRange_addBox(range, centre, size, rotation);
        } while (i < object->valueCount);
    }
}

extern "C" {

void NavTriangleList_clear(NavTriangleList *list)
{
    NavTriangleLink *node = list->end->next;
    while (node != list->end) {
        NavTriangleNode *present = (NavTriangleNode *)node;
        node = node->next;
        NavTriangleList_freeNodes(present, 1);
    }
    NavTriangleNode *end = list->end;
    end->next = end;
    end->previous = end;
}

/* The first function in the tables of the visitors: called for an entry, it calls the fourth with the same arguments. */
void NavRangeVisitor_call(TableVisitor *self, const simd::Octaword *name, void *value)
{
    typedef void (*Visit)(TableVisitor *, const simd::Octaword *, void *);
    (*(const Visit *const *)self)[3](self, name, value);
}

void NameMapVisitor_destruct(TableVisitor *self)
{
    self->vtable = NameMapVisitor_vtable;
}

void NameMapVisitor_delete(TableVisitor *self)
{
    self->vtable = NameMapVisitor_vtable;
    operator delete(self);
}

}
