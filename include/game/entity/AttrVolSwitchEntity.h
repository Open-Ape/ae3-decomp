#ifndef GAME_ENTITY_ATTRVOLSWITCHENTITY_H
#define GAME_ENTITY_ATTRVOLSWITCHENTITY_H

#include "game/entity.h"

/* A switch with its own table. */
struct AttrVolSwitchEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct AttrVolSwitchEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x1B0 bytes. */
struct AttrVolSwitchEntitySettings {
    u8 pad000[0x20];
    void *handler;              /* 0x020 */
    u8 pad024[0x30 - 0x24];
    simd::Octaword name;        /* 0x030 */
    simd::Octaword f050;
    simd::Octaword model;       /* 0x070 */
    simd::Octaword animation;   /* 0x090, or empty */
    simd::Octaword top, bottom; /* 0x0B0: names of the two boxes */
    simd::Octaword levels[4];   /* 0x0F0: more boxes, or empty */
    bool on;                    /* 0x170: begins with bottom */
    u8 pad171[0x1A0 - 0x171];
    f32 duration;               /* 0x1A0: time from one box to the next */
    u8 pad1A4[0x1B0 - 0x1A4];
};

/* What the handler gets. */
struct AttrVolSwitchEntityModel {
    simd::Vector position, direction;
    void *model;
};

/* A volume with an attribute, for example water, that changes between boxes. 0x650 bytes. */
struct AttrVolSwitchEntity : Entity {
    AttrVolSwitchEntityTrigger trigger; /* 0x58 */
    AttrVolSwitchEntity *owner;         /* 0x70: itself */
    AttrVolSwitchEntitySettings settings; /* 0x80 */
    void *model;                        /* 0x230 */
    AttrVolSwitchEntityModel modelData; /* 0x240 */
    f32 time;                           /* 0x270 */
    simd::Vector f280[4], f2C0[4];      /* matrices */
    AttrVolSwitchEntityTransform top, bottom; /* 0x300 */
    AttrVolSwitchEntityTransform *now, *before; /* 0x3E0: the box it goes to and the one it comes from */
    AttrVolSwitchEntityTransform current; /* 0x3F0 */
    s32 handle[2];                      /* 0x460: EntityHandle */
    void *states;                       /* 0x468: state machine, VStop at first */
    void *volume;                       /* 0x46C: its box moves with time */
    f32 f470;
    bool f474;
    s32 messages[2];                    /* 0x478: query("MessagePipe") */
    AttrVolSwitchEntityTransform levels[4]; /* 0x480 */
    s32 levelCount;                     /* 0x640 */
    s32 level;                          /* 0x644: message "inc" */

    AttrVolSwitchEntity();
    virtual ~AttrVolSwitchEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
