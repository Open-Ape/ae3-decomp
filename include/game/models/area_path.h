#ifndef GAME_MODELS_AREA_PATH_H
#define GAME_MODELS_AREA_PATH_H

/*
 * The way of a monkey through the areas of a stage. The ground is divided into areas with up to three neighbours each; a
 * monkey that flees, or goes back to its place, makes an AreaPath and walks from area to area.
 *
 *   path = new AreaPath(area, position, group, player's position, AREA_PATH_AWAY, 100.0f);    searches at once
 *   path->areas[0 ... length - 1]                                                              the way
 *   delete path
 */

#include "game/types.h"

#ifndef FLT_MAX
#define FLT_MAX 3.4028235e38f
#endif

struct AreaGroup;               /* a set of areas, for example the part of the stage where a monkey lives */
struct AreaPathEntry;

/* An area of the ground; only the part that the search reads. */
struct Area {
    struct Stage {
        u8 unknown_00[0x18];
        u8 marks[4];
    } *stage;
    u8 unknown_04[0x1C];
    u8 mark[4];                 /* 0x20 */
};

/* How one gets from an area to its neighbour. */
enum AreaLink {
    AREA_LINK_WALK = 0,
    AREA_LINK_TRACK = 1,        /* along a line of points */
    AREA_LINK_2 = 2             /* measured like AREA_LINK_WALK */
};

/* Three words read through an index operator. */
struct Triple {
    s32 value[3];
    s32 &operator[](s32 i) { return value[i]; }
};

struct AreaPathEntry {
    bool visited;               /* its cost is final */
    Area *area;
    struct Links {              /* the neighbours that have an entry too */
        s32 count;
        Triple entry;           /* 0x0C */
        Triple kind;            /* 0x18: AreaLink */
        Triple exit;            /* 0x24: which neighbour of the area it is */

        Links() : count(0) {}
    } links;                    /* 0x08 */
    s32 parent;                 /* 0x30: the entry before this one on the shortest way; -1: none */
    f32 cost;                   /* 0x34: length of that way */

    AreaPathEntry() : visited(false), parent(-1), cost(FLT_MAX) {}
};

/* Where a path leads. */
enum AreaPathMode {
    AREA_PATH_AWAY = 0,         /* to the area that is farthest from a point: monkeys that flee */
    AREA_PATH_TOWARD = 1        /* to the area that is nearest to a point */
};

/*
 * The shortest way from one area to another. The constructor does the whole search: it collects the areas around the start
 * (room for 256, which nobody checks), joins the ones that touch, finds the shortest way to each and keeps the way to the best one.
 */
struct AreaPath {
    Area **areas;               /* the areas of the way, from the start to the end */
    s32 length;                 /* how many; 0 if there is no way */
    AreaGroup *group;           /* the way stays inside, 0: anywhere */
    /* used by the search only */
    s32 count;
    AreaPathEntry *entries;     /* freed at the end of the constructor */

    /* From area start, position in it. Only areas within radius of the position count. If start is not in the group, the
     * way leads to the area of the group that is nearest to the position, whatever point and mode say. */
    AreaPath(Area *start, u128 position, AreaGroup *group, u128 point, s32 mode, f32 radius);
};

extern "C" {
/* The destructor of AreaPath. */
void AreaPath_destruct(AreaPath *self);
/* Which neighbour (0 to 2) of area i of the way is area i + 1. 0 if none is. */
s32 AreaPath_getExit(AreaPath *self, s32 i);

/* The steps of the constructor. */
void AreaPath_collect(AreaPath *self, Area *area, u128 centre, bool insideGroup, bool isNeighbour, f32 radius);
void AreaPath_link(AreaPath *self);
void AreaPath_search(AreaPath *self);
s32 AreaPath_findNearest(AreaPath *self, u128 point);
s32 AreaPath_findFarthest(AreaPath *self, u128 point);
void AreaPath_keep(AreaPath *self, s32 entry);
s32 AreaPath_indexOf(AreaPath *self, Area *area);

/* Functions of the areas; they belong to the area of the navigation. */
struct AreaMarks;
struct AreaMark;
struct AreaTrack;
void NavMark_clearAll(AreaMarks *);                        /* takes the marks from all areas of the stage */
s32 NavMark_get(AreaMark *);                          /* the mark of an area */
void NavMark_set(AreaMark *, s32);
u16 NavTriangle_getLinkCount(Area *);                              /* how many neighbours */
Area *NavTriangle_getNeighbour(Area *, s32 i);
s32 NavTriangle_getLinkKind(Area *, s32 i);                       /* how one gets to neighbour i: AreaLink */
AreaTrack *NavTriangle_getRoute(Area *, s32 i);
f32 NavRoute_getLength(AreaTrack *);                         /* its length */
simd::Floats NavTriangle_getCentre(Area *);                     /* the centre */
s32 NavRange_contains(AreaGroup *, Area *);                 /* is the area in the group? */
Area *NavRange_findNearest(AreaGroup *, u128 position);        /* the area of the group that is nearest to the position */
}

#endif
