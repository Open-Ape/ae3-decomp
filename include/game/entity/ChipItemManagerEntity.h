#ifndef GAME_ENTITY_CHIPITEMMANAGERENTITY_H
#define GAME_ENTITY_CHIPITEMMANAGERENTITY_H

#include "game/entity.h"

/* One chip or other small item that lies in the stage. */
struct ChipItem {
    u8 pad00[0x20];
    bool active;                /* 0x20 */
    s32 group;                  /* 0x24 */
    u8 pad28[4];
    s32 kind;                   /* 0x2C */
    u8 pad30[4];
    s32 handle;                 /* 0x34 */
    u8 pad38[4];
    u8 model[0x5C];             /* 0x3C */
    s32 steps;                  /* 0x98 */
    u8 pad9C[4];
    simd::Vector position;      /* 0xA0 */
    simd::Vector velocity;      /* 0xB0 */
    simd::Vector up;            /* 0xC0 */
    u8 padD0[4];
    f32 fallSpeed;              /* 0xD4 */
    u8 padD8[0x129 - 0xD8];
    bool attached;              /* 0x129 */
    u8 pad12A;
    bool timed;                 /* 0x12B */
    u8 pad12C;
    bool animating;             /* 0x12D */
    u8 pad12E[2];
    s32 frame;                  /* 0x130 */
    u8 pad134[0xC];
    simd::Vector scale;         /* 0x140 */
    u8 pad150[0x30];
};                              /* 0x180 */

struct ChipItemPart {
    u128 a, b;
    s32 c;

    ChipItemPart();
};

/* A sign that floats up where an item was taken. */
struct ChipItemMarker {
    simd::Vector position;
    s32 timer;
    s32 kind;
    u8 pad18[0x18];
};

struct ChipItemMarkers {
    u8 pad000[0x1C4];
    s32 last;                   /* 0x1C4 */
    u8 pad1C8[8];
    ChipItemMarker markers[16]; /* 0x1D0 */

    ChipItemMarkers();
};

/* Looks after the chips that lie in a stage. */
struct ChipItemManagerEntity : Entity {
    enum { CHIPS = 64 };

    s32 f58, f5C, f60, f64, f68, f6C;
    s32 group;                  /* 0x70 */
    ChipItem *chips;            /* 0x74: room for all chips */
    s16 *used;                  /* 0x78: numbers of the chips in use */
    s32 usedCount;              /* 0x7C */
    ChipItemPart part;          /* 0x80 */
    ChipItemMarkers markers;    /* 0xB0 */

    ChipItemManagerEntity();
    virtual ~ChipItemManagerEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};                              /* 0x580 */

#endif
