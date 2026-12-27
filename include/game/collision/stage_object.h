#ifndef GAME_COLLISION_STAGE_OBJECT_H
#define GAME_COLLISION_STAGE_OBJECT_H

/*
 * The places that the file of a stage lists by names, as far as collision, cameras and effects read them: "navrange..." is a
 * box in which monkeys walk (nav_graph.cpp), "vol..." a box or cylinder with water, lava and so on (volume_kinds.cpp),
 * "camparam..." a box with other settings for the camera (area_camera.cpp), "fx_..." a place with an effect (placer.cpp).
 */

#include "game/types.h"

enum StageObjectShape {
    STAGE_OBJECT_POINT = 0,     /* no size */
    STAGE_OBJECT_BOX = 1,
    STAGE_OBJECT_CYLINDER = 3
};

/* One place. */
struct StageObject {
    simd::Octaword name;        /* 0x00: only its beginning says what the place is for */
    simd::Vector center;        /* 0x20 */
    simd::Vector rotation;      /* 0x30: a quaternion */
    simd::Vector size;          /* 0x40 */
    s32 shape;                  /* 0x50: StageObjectShape */
    s32 valueCount;             /* 0x54 */
    s32 unknown_58;
    const simd::Octaword *values;   /* 0x5C: for a navrange the ranges to which it belongs, for a vol its kind */
};

struct StageLayout;

/* Something that goes through all places of a stage. PlaceholderTable_visit calls visit for each. */
struct StageObjectVisitor {
    virtual void visit(const StageObject *object) = 0;  /* 0x00 */
    virtual ~StageObjectVisitor() {}                    /* 0x04, 0x08 */
};

extern "C" void PlaceholderTable_visit(StageLayout *layout, StageObjectVisitor *visitor);

#endif
