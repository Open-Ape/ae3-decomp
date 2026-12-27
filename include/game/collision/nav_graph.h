#ifndef GAME_COLLISION_NAV_GRAPH_H
#define GAME_COLLISION_NAV_GRAPH_H

/*
 * Where monkeys and enemies can walk: a mesh of triangles that lie on the ground of a stage (NavGraph).
 *
 * A stage has up to three of these graphs, navGraphs[]: one for the monkeys, one for the enemies and an additional one
 * (files nav_monkey.nav, nav_enemy.nav, nav_extra0.nav). Each triangle knows its neighbours. A creature remembers the triangle
 * it stands on, asks it whether the next position is still inside, and if not, walks over the edges into the next triangle or
 * stops at the border. The search for a way (area models, file piece) goes from triangle to triangle.
 *
 * A NavRange is a part of a graph with a name: the triangles whose centre lies in the boxes of this name in the stage. The name
 * is that of a monkey; a monkey for which there is a range looks for its ways only there.
 *
 * Whether a point is inside of a triangle is decided in the ground plan (x and z) alone; the height does not count.
 * Lengths are in units of the stage.
 */

#include "game/types.h"

struct NavGraph;
struct NavTriangle;

/* Which graph of navGraphs[]. */
enum NavGraphIndex {
    NAV_GRAPH_MONKEYS = 0,
    NAV_GRAPH_ENEMIES = 1,
    NAV_GRAPH_EXTRA = 2,
    NAV_GRAPH_COUNT = 3
};

/* How a triangle is joined to a neighbour. */
enum NavLinkKind {
    NAV_LINK_EDGE = 0,      /* they share an edge: just walk */
    NAV_LINK_ROUTE = 1,     /* along a line of points (NavRoute) */
    NAV_LINK_SPECIAL = 2    /* with an entry of the file's list of links; its content seems to be unused */
};

/* The file ------------------------------------------------------------------------------------------------------------- */

struct NavPoint {
    f32 x, y, z, w;
};

/* list[i]. matching device: with the offset as a variable of its own it is added to the address, not the other way round. */
static inline u16 navNumberAt(const u16 *list, s32 i)
{
    s32 offset = i * 2;
    return *(const u16 *)((const u8 *)list + offset);
}

struct NavTriangleData {
    u16 area;               /* 0x00: which name of an area; 0xFFFF for none */
    u16 linkCount;          /* 0x02: how many neighbours, up to 3 */
    u16 neighbours[3];      /* 0x04: indices of triangles */
    u16 linkKinds[3];       /* 0x0A: NavLinkKind for each neighbour */
    u16 linkIndices[3];     /* 0x10: where its route begins, or which entry of the links; depends on the kind */
    u16 cornerCount;        /* 0x16: 3 */
    u16 corners[3];         /* 0x18: indices of points */

    s32 neighbour(s32 link) const { return navNumberAt(neighbours, link); }
    s32 linkKind(s32 link) const { return navNumberAt(linkKinds, link); }
    s32 corner(s32 i) const { return navNumberAt(corners, i); }
};

/* sizeof is 0x1E */

struct NavAreaName {
    char text[0x20];
};

struct NavLinkData {
    u8 unknown_00[0x20];
};

/* A list of numbers with its length in front: the triangles of a cell of the grid, or the points of a route. */
struct NavIndexList {
    u16 count;
    u16 indices[1];

    u16 at(s32 i) const { return navNumberAt(indices, i); }
};

/* The beginning of a .nav file. A grid lies over the stage; each of its cells lists the triangles that touch it. */
struct NavFile {
    f32 left, back;                 /* 0x00: smallest x and z of the grid */
    u8 unknown_08[0x10 - 0x08];     /* probably the largest x and z */
    f32 cellWidth, cellDepth;       /* 0x10 */
    s32 columns, rows;              /* 0x18: number of cells along x and z */
    u8 unknown_20[0x24 - 0x20];
    s32 triangleCount;              /* 0x24 */
    u8 unknown_28[0x34 - 0x28];
    s32 routeCount;                 /* 0x34 */
    /* where the lists begin, in bytes from the beginning of the file */
    s32 cellLists;                  /* 0x38 */
    s32 triangles;                  /* 0x3C */
    s32 points;                     /* 0x40 */
    s32 links;                      /* 0x44 */
    s32 areaNames;                  /* 0x48 */
    s32 routes;                     /* 0x4C */
    u16 cells[1];                   /* 0x50: for each cell where its list begins, in numbers of 16 bits from cellLists */
};

/* The addresses of the lists of a loaded file. */
struct NavTables {
    const NavFile *file;                /* 0x00 */
    const NavFile *grid;                /* 0x04: the same address */
    const u16 *cellLists;               /* 0x08: NavIndexList for each cell */
    const NavTriangleData *triangles;   /* 0x0C */
    const NavPoint *points;             /* 0x10 */
    const NavLinkData *links;           /* 0x14 */
    const NavAreaName *areaNames;       /* 0x18 */
    const u16 *routes;                  /* 0x1C: NavIndexList for each route, one behind the other */

    NavTables(const NavFile *f)
        : file(f), grid(f), cellLists((const u16 *)((const u8 *)f + f->cellLists)),
          triangles((const NavTriangleData *)((const u8 *)f + f->triangles)),
          points((const NavPoint *)((const u8 *)f + f->points)), links((const NavLinkData *)((const u8 *)f + f->links)),
          areaNames((const NavAreaName *)((const u8 *)f + f->areaNames)), routes((const u16 *)((const u8 *)f + f->routes)) {}

    /* The triangles of a cell of the grid. */
    const NavIndexList *cell(s32 column, s32 row) const
    {
        return (const NavIndexList *)(cellLists + grid->cells[column + row * grid->columns]);
    }
};

/* The graph ------------------------------------------------------------------------------------------------------------ */

/*
 * A number that a search writes on each triangle ("seen already"), and that can be cleared on all triangles at once: the
 * graph counts its searches, and a number from an earlier search counts as 0. The graph has one of these for all, and each
 * triangle has its own, which points to that of the graph.
 */
struct NavMark {
    NavTriangle *triangles;     /* 0x00: in the graph: its list of triangles */
    NavMark *all;               /* 0x04: in a triangle: the one of the graph */
    s32 value;                  /* 0x08: in a triangle: the number; in the graph: how many triangles there are */
    u32 search;                 /* 0x0C: in the graph: counts the searches; in a triangle: from which search the number is */

    NavMark();
    ~NavMark();
};

/* matching device: a vector with an empty constructor, and the memory for the points as a part with a constructor. */
struct RoutePoint {
    u128 quad;
    RoutePoint() {}
};

struct RoutePoints {
    RoutePoint *first;
    RoutePoints(s32 count) { first = new RoutePoint[count]; }
};

/* The points along which a creature gets from one triangle to a neighbour that does not touch it. */
struct NavRoute {
    s32 count;
    RoutePoints points;

    NavRoute(s32 count);
    ~NavRoute();
};

struct NavTriangle {
    NavGraph *graph;                /* 0x00 */
    NavRoute *routes[3];            /* 0x04: for each neighbour of the kind NAV_LINK_ROUTE */
    const NavLinkData *links[3];    /* 0x10: for each neighbour of the kind NAV_LINK_SPECIAL */
    const NavAreaName *area;        /* 0x1C: the name of the area it belongs to, or 0 */
    NavMark mark;                   /* 0x20 */
    const NavTriangleData *data;    /* 0x30: its entry in the file */
    simd::Vector corners[3];        /* 0x40 */

    NavTriangle(NavGraph *graph);
    ~NavTriangle();
};

/* sizeof is 0x70 */

struct NavGraph {
    NavTables *tables;              /* 0x00: 0 until a file is loaded */
    NavTriangle *triangles;         /* 0x04 */
    s32 shownError;                 /* 0x08: which of the errors is on the screen in detail */
    s32 errorCount;                 /* 0x0C: triangles that do not lie on the ground; -1 until dispErrNavigation counted them */
    NavTriangle **errors;           /* 0x10 */
    s32 triangleCount;              /* 0x14 */
    NavMark marks;                  /* 0x18 */

    NavGraph();
    ~NavGraph();
    /* Makes the graph from a .nav file, which must stay in memory. */
    void load(const void *file);
    /* Debug: draws all triangles that do not lie on the ground. */
    void dispErrNavigation(simd::Vector color, simd::Vector errorColor);
};

/* sizeof is 0x28 */

/* The triangles of a range: a list of the C++ library (std::list<NavTriangle *>). */
struct NavTriangleLink {
    NavTriangleLink *next, *previous;
};
struct NavTriangleNode : NavTriangleLink {
    NavTriangle *triangle;
};
struct NavTriangleList;
extern "C" void NavTriangleList_destruct(NavTriangleList *self);
struct NavTriangleList {
    NavTriangleNode *end;           /* the node without a triangle that closes the ring */

    ~NavTriangleList() { NavTriangleList_destruct(this); }
};

/* A named part of a graph. */
struct NavRange {
    NavGraph *graph;
    NavTriangleList *triangles;

    ~NavRange();
};

/* The part of a line that is left after cutting it with edges: from origin + low * direction to origin + high * direction. */
struct NavRay {
    simd::Vector origin, direction;
    f32 low, high;
};

/* A way on foot in a straight line, and where it ends. */
struct NavWalk {
    simd::Vector start, end;
    NavTriangle *triangle;          /* 0x20: the triangle in which it ends; 0 if the way came back to the first one */
    simd::Vector point;             /* 0x30: where it ends */
};

struct StageLayout;     /* stagePlaceholders: the objects that the file of the stage lists */

extern "C" {
extern NavGraph *navGraphs[NAV_GRAPH_COUNT];    /* made for each stage; a graph without a file has no triangles */
extern NavGraph *navGraph_enemies;              /* navGraphs[NAV_GRAPH_ENEMIES] under a name of its own */

/* What a triangle knows */
s32 NavTriangle_getLinkCount(NavTriangle *self);
NavTriangle *NavTriangle_getNeighbour(NavTriangle *self, s32 link);     /* 0 if there are not so many */
s32 NavTriangle_getLinkKind(NavTriangle *self, s32 link);               /* NavLinkKind */
NavRoute *NavTriangle_getRoute(NavTriangle *self, s32 link);
const NavLinkData *NavTriangle_getLinkData(NavTriangle *self, s32 link);
const char *NavTriangle_getAreaName(NavTriangle *self);                 /* 0 for none */
u128 NavTriangle_getCorner(NavTriangle *self, s32 corner);
u128 NavTriangle_getCentre(NavTriangle *self);
/* The two corners that this triangle shares with a neighbour. */
void NavTriangle_getSharedCorners(NavTriangle *self, s32 link, u128 *first, u128 *second);
/* The edge to a neighbour: 0 for corner 0 to 1, 1 for 1 to 2, 2 for 2 to 0; -1 without a neighbour. */
s32 NavTriangle_getSharedEdge(NavTriangle *self, s32 link);

/* Positions and ways */
/* Whether the point is inside in the ground plan, or outside by at most `margin`. */
bool NavTriangle_contains(NavTriangle *self, u128 point, f32 margin);
/* Where the way from start to end leaves this triangle, or its end; the second one stays `margin` nearer to the centre. */
simd::Floats NavTriangle_clip(NavTriangle *self, simd::Floats start, simd::Floats end);
simd::Vector NavTriangle_clipInside(NavTriangle *self, simd::Vector start, simd::Vector end, f32 margin);
/* From a point in this triangle into a direction for a length, as far as there are triangles. Returns the end and stores the
 * last triangle; (0, 0, 0, 0) if the point is outside. */
u128 NavTriangle_followRay(NavTriangle *self, u128 point, u128 direction, f32 length, NavTriangle **last);
/* The same between two points. `last` becomes 0 if the start is outside or if the way came back to this triangle, which
 * happens when it runs through a corner: then `cameBack` is set and the caller tries again with another end. */
u128 NavTriangle_walk(NavTriangle *self, u128 from, u128 to, NavTriangle **last, bool *cameBack);
/* The same; where the way was stopped by the border, the result is `margin` nearer to the centre of the last triangle. */
u128 NavTriangle_walkInside(NavTriangle *self, u128 from, u128 to, f32 margin, NavTriangle **last);

/* Debug: draws the triangle a little above the ground, filled or only its outline. */
void NavTriangle_draw(NavTriangle *self, u128 color, s32 outline);

/* The graph */
NavTriangle *NavGraph_getTriangle(NavGraph *self, u32 index);
NavTriangle *NavGraph_findTriangle(NavGraph *self, u128 point);         /* the one that contains it, or 0 */
NavTriangle *NavGraph_findNearestTriangle(NavGraph *self, u128 point);  /* the one with the nearest centre */
void NavGraph_draw(NavGraph *self, u128 unused, u128 routeColor);       /* debug: all triangles and routes */
void navGraphs_create();
void navGraphs_delete();

/* Searches through the graph */
void NavMark_clearAll(NavMark *self);
s32 NavMark_get(NavMark *self);
void NavMark_set(NavMark *self, s32 value);

s32 NavRoute_getPointCount(NavRoute *self);
u128 NavRoute_getPoint(NavRoute *self, u32 index);
void NavRoute_setPoint(NavRoute *self, u32 index, u128 point);
f32 NavRoute_getLength(NavRoute *self);

/* Ranges */
void NavRange_construct(NavRange *self, NavGraph *graph);
void navRanges_load(NavGraph *graph, StageLayout *layout);
void navRanges_delete();
NavRange *navRange_find(const simd::Octaword *name);                    /* 0 if the stage has none for this monkey */
void NavRange_addBox(NavRange *self, u128 centre, simd::Vector size, u128 rotation);
void NavRange_add(NavRange *self, NavTriangle *triangle);
void NavRange_remove(NavRange *self, NavTriangle *triangle);
bool NavRange_contains(NavRange *self, NavTriangle *triangle);
NavTriangle *NavRange_findNearest(NavRange *self, u128 point);          /* 0 if the range is empty */

/* The square of the distance from a point to a turned box, 0 inside. `nearest` may be 0; it gets the nearest point of the box. */
f32 squaredDistanceToBox(u128 centre, simd::Vector size, u128 rotation, u128 point, simd::Vector *nearest);
}

#endif
