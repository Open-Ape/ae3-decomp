#ifndef GAME_ENTITY_PLATFORMENTITY_H
#define GAME_ENTITY_PLATFORMENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct PlatformEntity;

/* What the object is made from. 0x240 bytes. */
typedef struct PlatformEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
    SimdOctaword model;           /* 0x040 */
    SimdOctaword animation;       /* 0x060, or empty */
    void *listener;                 /* 0x080: gets the place and the model in each frame, or 0 */
    u8 pad084[0x90 - 0x84];
    SimdOctaword f090;
    SimdOctaword path;            /* 0x0B0 */
    f32 f0D0;
    u8 pad0D4[0xE0 - 0xD4];
    SimdOctaword trigger;         /* 0x0E0: the object whose trigger it watches, or empty */
    SimdOctaword roller;          /* 0x100: "watch_roller", or empty */
    SimdOctaword touchKind;       /* 0x120: "norm": a touch also hits the player */
    f32 f140;
    u8 pad144[0x150 - 0x144];
    SimdOctaword plugin;          /* 0x150: "EscalatorPlugin", "FloatFlorePlugin" or empty */
    u8 pluginSettings[0x20];        /* 0x170: only the floating floor uses it */
    SimdOctaword touchMeaning;    /* 0x190: what a touch does: "damage2player", "drag2player", ... */
    SimdOctaword bone;            /* 0x1B0: the bone of the model that carries, or empty */
    SimdOctaword f1D0;
    SimdOctaword animationSource; /* 0x1F0: the object whose value is the time of the animation, or empty */
    b8 nearOnly;                  /* 0x210: enters its shapes only while the player is near */
    u8 pad211[0x220 - 0x211];
    SimdOctaword shapes;          /* 0x220: name of extra shapes, or empty */
} PlatformEntitySettings;

/* Where the object is and what it looks like; the listener gets it. */
typedef struct PlatformEntityPlace {
    SimdVector position, direction;
    void *model;
} PlatformEntityPlace;

/* What query("monkey_ride") returns. */
typedef struct PlatformEntityMonkeyRide {
    void *vtable;
    struct PlatformEntity *owner;
    SimdOctaword f10;
    SimdOctaword monkey;          /* 0x30: "respawn_monkey_name" */
    b8 pending;                   /* 0x50: the message "spawn_monkey" makes the monkey once */
} PlatformEntityMonkeyRide;

/* A place in the deque of matrices; a matrix is four vectors. */
typedef struct PlatformEntityIterator {
    SimdVector *cur, *first, *last, **node;
} PlatformEntityIterator;

/* The last matrices, a deque with eight of them in a block. */
typedef struct PlatformEntityHistory {
    void *map;
    u32 capacity;
    PlatformEntityIterator begin, end;
} PlatformEntityHistory;

/* A platform that moves along a path and carries, drags or hurts what touches it. */
#ifdef __cplusplus
struct PlatformEntity : Entity {
#else
typedef struct PlatformEntity {
    ENTITY_FIELDS
#endif
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x058 */
#else
    u8 trigger[0x18];
#endif
    PlatformEntitySettings settings;    /* 0x070 */
    void *model;                        /* 0x2B0 */
    u8 pad2B4[0x2C0 - 0x2B4];
    PlatformEntityPlace place;          /* 0x2C0 */
    s32 path;                           /* 0x2F0: index of settings.path */
    f32 time;                           /* 0x2F4 */
    f32 touchTime;                      /* 0x2F8: since the last touch */
    u8 pad2FC[0x300 - 0x2FC];
    SimdVector local[4];                /* 0x300 */
    SimdVector change[4];               /* 0x340: how the matrix changed in this frame */
    u8 mover[0x30];                     /* 0x380: moves it along the path */
    f32 animationTime;                  /* 0x3B0 */
    void *plugin;                       /* 0x3B4 */
    u8 pad3B8[0x3C0 - 0x3B8];
    SimdVector base[4];                 /* 0x3C0: the matrix that the mover gives */
    void *pathMotion;                   /* 0x400 */
    s32 updates;                        /* 0x404 */
    s32 frames;                         /* 0x408: counts preDraw */
    s32 messages[2];                    /* 0x40C: query("MessagePipe") */
    b8 visible;                         /* 0x414 */
    u8 pad415[0x420 - 0x415];
    SimdVector world[4];                /* 0x420: local times the matrix of the plugin */
    s32 motionEvents[4];                /* 0x460 */
    b8 f470;
    u8 pad471[0x480 - 0x471];
    SimdVector movement;                /* 0x480: of this frame */
    void *shapes;                       /* 0x490: made from settings.shapes, or 0 */
    u8 pad494[0x4A0 - 0x494];
    PlatformEntityMonkeyRide ride;      /* 0x4A0 */
    void *soundHolder;                  /* 0x500: query("SeEntHolder") makes it */
    u8 pad504[0x510 - 0x504];
    u8 transmitter[0x80];               /* 0x510: query("InfTransmitter") */
    PlatformEntityHistory history;      /* 0x590 */
    void *snap;                         /* 0x5B8: holds the player for "snapplayer", or 0 */
    b8 f5BC;                            /* the shapes of the model are entered while it is set */
    u8 pad5BD[0x5C0 - 0x5BD];
    SimdVector dragBase[4];             /* 0x5C0 */
    f32 nearDistance;                   /* 0x600: "len_add_col" */
#ifdef __cplusplus

    PlatformEntity();
    virtual ~PlatformEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} PlatformEntity;
#endif

#endif
