#ifndef GAME_ENTITY_PLATFORMENTITY_H
#define GAME_ENTITY_PLATFORMENTITY_H

#include "game/entity.h"

struct PlatformEntity;

/* What query("Trigger") returns: a switch with its own table. */
struct PlatformEntityTrigger {
    void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* What the object is made from. 0x240 bytes. */
struct PlatformEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
    simd::Octaword model;           /* 0x040 */
    simd::Octaword animation;       /* 0x060, or empty */
    void *listener;                 /* 0x080: gets the place and the model in each frame, or 0 */
    u8 pad084[0x90 - 0x84];
    simd::Octaword f090;
    simd::Octaword path;            /* 0x0B0 */
    f32 f0D0;
    u8 pad0D4[0xE0 - 0xD4];
    simd::Octaword trigger;         /* 0x0E0: the object whose trigger it watches, or empty */
    simd::Octaword roller;          /* 0x100: "watch_roller", or empty */
    simd::Octaword touchKind;       /* 0x120: "norm": a touch also hits the player */
    f32 f140;
    u8 pad144[0x150 - 0x144];
    simd::Octaword plugin;          /* 0x150: "EscalatorPlugin", "FloatFlorePlugin" or empty */
    u8 pluginSettings[0x20];        /* 0x170: only the floating floor uses it */
    simd::Octaword touchMeaning;    /* 0x190: what a touch does: "damage2player", "drag2player", ... */
    simd::Octaword bone;            /* 0x1B0: the bone of the model that carries, or empty */
    simd::Octaword f1D0;
    simd::Octaword animationSource; /* 0x1F0: the object whose value is the time of the animation, or empty */
    bool nearOnly;                  /* 0x210: enters its shapes only while the player is near */
    u8 pad211[0x220 - 0x211];
    simd::Octaword shapes;          /* 0x220: name of extra shapes, or empty */
};

/* Where the object is and what it looks like; the listener gets it. */
struct PlatformEntityPlace {
    simd::Vector position, direction;
    void *model;
};

/* What query("monkey_ride") returns. */
struct PlatformEntityMonkeyRide {
    void *vtable;
    PlatformEntity *owner;
    simd::Octaword f10;
    simd::Octaword monkey;          /* 0x30: "respawn_monkey_name" */
    bool pending;                   /* 0x50: the message "spawn_monkey" makes the monkey once */
};

/* A place in the deque of matrices; a matrix is four vectors. */
struct PlatformEntityIterator {
    simd::Vector *cur, *first, *last, **node;
};

/* The last matrices, a deque with eight of them in a block. */
struct PlatformEntityHistory {
    void *map;
    u32 capacity;
    PlatformEntityIterator begin, end;
};

/* A platform that moves along a path and carries, drags or hurts what touches it. */
struct PlatformEntity : Entity {
    PlatformEntityTrigger trigger;      /* 0x058 */
    PlatformEntitySettings settings;    /* 0x070 */
    void *model;                        /* 0x2B0 */
    PlatformEntityPlace place;          /* 0x2C0 */
    s32 path;                           /* 0x2F0: index of settings.path */
    f32 time;                           /* 0x2F4 */
    f32 touchTime;                      /* 0x2F8: since the last touch */
    simd::Vector local[4];              /* 0x300 */
    simd::Vector change[4];             /* 0x340: how the matrix changed in this frame */
    u8 mover[0x30];                     /* 0x380: moves it along the path */
    f32 animationTime;                  /* 0x3B0 */
    void *plugin;                       /* 0x3B4 */
    simd::Vector base[4];               /* 0x3C0: the matrix that the mover gives */
    void *pathMotion;                   /* 0x400 */
    s32 updates;                        /* 0x404 */
    s32 frames;                         /* 0x408: counts preDraw */
    s32 messages[2];                    /* 0x40C: query("MessagePipe") */
    bool visible;                       /* 0x414 */
    simd::Vector world[4];              /* 0x420: local times the matrix of the plugin */
    s32 motionEvents[4];                /* 0x460 */
    bool f470;
    simd::Vector movement;              /* 0x480: of this frame */
    void *shapes;                       /* 0x490: made from settings.shapes, or 0 */
    u8 pad494[0x4A0 - 0x494];
    PlatformEntityMonkeyRide ride;      /* 0x4A0 */
    void *soundHolder;                  /* 0x500: query("SeEntHolder") makes it */
    u8 pad504[0x510 - 0x504];
    u8 transmitter[0x80];               /* 0x510: query("InfTransmitter") */
    PlatformEntityHistory history;      /* 0x590 */
    void *snap;                         /* 0x5B8: holds the player for "snapplayer", or 0 */
    bool f5BC;                          /* the shapes of the model are entered while it is set */
    simd::Vector dragBase[4];           /* 0x5C0 */
    f32 nearDistance;                   /* 0x600: "len_add_col" */

    PlatformEntity();
    virtual ~PlatformEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
