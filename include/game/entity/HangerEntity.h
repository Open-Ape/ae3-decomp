#ifndef GAME_ENTITY_HANGERENTITY_H
#define GAME_ENTITY_HANGERENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* What the object is made from. 0xC0 bytes. */
typedef struct HangerEntitySettings {
    SimdOctaword f00;
    SimdOctaword name;    /* 0x20 */
    SimdOctaword motion;  /* 0x40 */
    SimdOctaword model;   /* 0x60 */
    f32 time;               /* 0x80: where the motion begins */
    b8 boxed;             /* 0x84: its shape is a box, not the one of the model */
    f32 angle;              /* 0x88: degrees, of the bar against the model */
    f32 height, width;      /* 0x8C: of the bar */
    u8 pad94[0xA0 - 0x94];
    SimdOctaword clock;   /* 0xA0: another object whose "ValueIfc" gives the time of the motion, or empty */
} HangerEntitySettings;

/* A bar that moves along a motion; the player hangs on it. 0x320 bytes. */
#ifdef __cplusplus
struct HangerEntity : Entity {
#else
typedef struct HangerEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    HangerEntitySettings settings;      /* 0x60 */
    void *motionData;                   /* 0x120: from settings.motion */
    void **motion;                      /* 0x124: samples motionData */
    void *model;                        /* 0x128 */
    f32 time;                           /* 0x12C: place on the motion */
    f32 speed;                          /* 0x130: of time; turns around at both ends */
    s32 frames;                         /* 0x134 */
    u8 pad138[0x140 - 0x138];
    SimdVector origin;                  /* 0x140: of the model */
    b8 touched;                         /* 0x150: by the player in this frame */
    f32 distance;                       /* 0x154: from left to touchOnBar */
    void *states;                       /* 0x158: state machine, VWaitingForTouchState at first */
    u8 pad15C[0x160 - 0x15C];
    SimdVector left, right;             /* 0x160: ends of the bar */
    SimdVector touchOnBar;              /* 0x180: the point of the bar next to touch */
    SimdVector touch;                   /* 0x190 */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x1A0: on for a short time after a touch */
#else
    u8 trigger[0x18];
#endif
    b8 started;                         /* 0x1B8 */
    u8 pad1B9[0x1C0 - 0x1B9];
    SimdVector playerPosition;          /* 0x1C0: on the bar */
    s32 messages[2];                    /* 0x1D0: query("MessagePipe") */
    u8 pad1D8[0x1E0 - 0x1D8];
    SimdVector velocity;                /* 0x1E0: per frame */
    f32 heading;                        /* 0x1F0: of the bar */
    u8 pad1F4[0x200 - 0x1F4];
    SimdVector f200[4];                 /* 0x200: matrix */
    f32 touchTime;                      /* 0x240: since the last touch */
    u8 pad244[0x250 - 0x244];
    SimdVector history[3][4];           /* 0x250: the last three matrices, by frame modulo 3 */
    s32 historyFrame;                   /* 0x310 */
    f32 turn;                           /* 0x314: added to heading, 0 or pi: the side from which the player came */
    u8 pad318[0x320 - 0x318];
#ifdef __cplusplus

    HangerEntity();
    virtual ~HangerEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} HangerEntity;
#endif

#endif
