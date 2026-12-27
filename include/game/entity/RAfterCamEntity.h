#ifndef GAME_ENTITY_RAFTERCAMENTITY_H
#define GAME_ENTITY_RAFTERCAMENTITY_H

#include "game/entity.h"

/* What the object is made from. 0x90 bytes. */
typedef struct RAfterCamEntitySettings {
    SimdOctaword name;            /* also the name of the camera */
    SimdOctaword path;            /* 0x20: "path_name" */
    SimdOctaword watched;         /* 0x40: "watch_value_path", the object whose value is the time on the path */
    f32 timeEnabled;                /* 0x60: seconds of the change to this camera */
    f32 timeDisabled;               /* 0x64: seconds of the change back */
    SimdVector eye;               /* 0x70: "x_eye_pos", ..., below the point on the path */
    SimdVector look;              /* 0x80: "x_ref_pos", ... */
} RAfterCamEntitySettings;

/* A camera on a path that follows the value of another object. The messages "on" and "off" switch it. */
#ifdef __cplusplus
struct RAfterCamEntity : Entity {
#else
typedef struct RAfterCamEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    RAfterCamEntitySettings settings;   /* 0x060 */
    f32 touchTime;                      /* 0x0F0: since the player touched it, 100 at first */
    s32 on;                             /* 0x0F4 */
    b8 cameraMade;                      /* 0x0F8: the first preDraw makes the camera */
    void *camera;                       /* 0x0FC */
    s32 messages[2];                    /* 0x100: query("MessagePipe") */
    void *path;                         /* 0x108 */
    u8 pad10C[0x110 - 0x10C];
    SimdVector matrix[4];               /* 0x110: the point on the path */
    const void *comment;                /* 0x150: query("QueryComment") */
    struct RAfterCamEntity *commentOwner;      /* 0x154: itself */
    u8 pad158[0x160 - 0x158];
#ifdef __cplusplus

    RAfterCamEntity();
    virtual ~RAfterCamEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};
#else
} RAfterCamEntity;
#endif
                                     /* 0x160 */

#endif
