#ifndef GAME_ENTITY_TRAVELDEMOMANAGERENTITY_006B7120_H
#define GAME_ENTITY_TRAVELDEMOMANAGERENTITY_006B7120_H

#include "game/entity.h"

struct Model;

/* An animation time that goes to a target. */
struct TravelDemoTime {
    f32 value, step, target;
    s32 mode;                       /* 1: by a part of the way that is left, else by step */
    f32 rate;
    bool wraps;
};

/* What is shown: 0 and 1 have a model. */
struct TravelDemoItem { s32 type, id; };

/* Shows an item at the station: camera, swaying model, text and voice. */
struct TravelDemoManagerEntity_006B7120 : Entity {
    void *parts;                        /* 0x058: the parts of its screen */
    u8 pad5C[4];
    void *camera;                       /* 0x060 */
    void *previousCamera;               /* 0x064 */
    Model *model;                       /* 0x068 */
    Model *secondModel;                 /* 0x06C, or 0 */
    TravelDemoTime motion;              /* 0x070 */
    f32 pitch, yaw;                     /* 0x088: phases of the slow sway */
    simd::Vector modelPosition;         /* 0x090 */
    s32 comment;                        /* 0x0A0: handle of the text */
    s32 wait;                           /* 0x0A4: frames */
    u8 padA8[8];
    TravelDemoItem item;                /* 0x0B0 */
    u8 padB8[8];
    simd::Vector f0C0, f0D0;
    void *dialog;                       /* 0x0E0 */
    s32 state;                          /* 0x0E4 */
    s32 frames;                         /* 0x0E8 */
    bool active, closing;               /* 0x0EC */
    bool commented;                     /* 0x0EE: the text was shown before */
    s32 answer;                         /* 0x0F0: of the dialog */
    s32 voice;                          /* 0x0F4 */
    f32 volume;                         /* 0x0F8 */
    const void *stationDemo;            /* 0x0FC: query("stationDemoIF") */
    TravelDemoManagerEntity_006B7120 *stationDemoOwner; /* 0x100: itself */
    u8 pad104[0xC];
    u8 list[0x40];                      /* 0x110: a part with its own table and owner */

    TravelDemoManagerEntity_006B7120();
    virtual ~TravelDemoManagerEntity_006B7120() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};                                      /* 0x150 */

#endif
