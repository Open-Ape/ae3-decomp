#ifndef GAME_ENTITY_MGSMETALENTITY_H
#define GAME_ENTITY_MGSMETALENTITY_H

#include "game/entity.h"

/* The boss itself; the functions of its states get a pointer to this. */
typedef struct MGSMetalBody {
    SimdVector position;
    SimdVector direction;     /* 0x10 */
    SimdVector start, end;    /* 0x20: it moves between these two */
    SimdVector corners[4];    /* 0x40: the body tilts with them */
    f32 cornerSpeeds[4];        /* 0x80 */
    SimdVector cameraFrom;    /* 0x90 */
    SimdVector cameraAhead;   /* 0xA0 */
    SimdVector eye;           /* 0xB0: the middle between two bones */
    SimdVector facing;        /* 0xC0: from there to the player, follows slowly */
    SimdVector gunAxis[3];    /* 0xD0 */
    SimdVector gunDirection[3]; /* 0x100 */
    SimdVector gunPosition[3]; /* 0x130 */
    SimdVector cannonAxis[3]; /* 0x160 */
    SimdVector cannonDirection[3]; /* 0x190 */
    SimdVector cannonPosition[3]; /* 0x1C0 */
    s64 serial;                 /* 0x1F0: of the last hit */
    s64 attackSerial;           /* 0x1F8: of its own hits */
    struct Entity *owner;              /* 0x200 */
    void *model;                /* 0x204 */
    f32 angle;                  /* 0x208: of two turning bones */
    f32 turnSpeed;              /* 0x20C */
    f32 targetTurnSpeed;        /* 0x210 */
    f32 turnRate;               /* 0x214 */
    f32 blend;                  /* 0x218: between the two color tables */
    f32 targetBlend;            /* 0x21C */
    f32 blendRate;              /* 0x220 */
    f32 progress;               /* 0x224: percent of the way from start to end */
    f32 progressOffset;         /* 0x228 */
    f32 cameraRate;             /* 0x22C */
    f32 playerDistance;         /* 0x230 */
    f32 flash;                  /* 0x234: seconds after a hit */
    f32 stun;                   /* 0x238: seconds in which it cannot be hit again */
    f32 f23C, f240, f244;
    f32 gunTime;                /* 0x248: below 0 when the guns are off */
    f32 gunTimers[3];           /* 0x24C */
    f32 cannonTime;             /* 0x258 */
    f32 cannonTimers[3];        /* 0x25C */
    f32 missileTime;            /* 0x268 */
    f32 missileTimer;           /* 0x26C */
    f32 f270;
    s32 range;                  /* 0x274: 0 = player near, 1 = middle, 2 = far */
    s32 stage;                  /* 0x278: rises from 0 to 3 as the health falls */
    s32 health;                 /* 0x27C */
    s32 flags;                  /* 0x280: 0x20000000 = can be hit, 0x40000000 = beaten */
    s32 options;                /* 0x284: cleared in every frame; 1 = it hits what is between its two front bones and only some hits count */
    s32 mode;                   /* 0x288: the state */
    s32 i28C;
    s32 movingCorners;          /* 0x290: one bit each */
    u8 pad294[0x2A0 - 0x294];
    u8 hitEffect[0x20];         /* 0x2A0: started by a hit */
    s32 hitEffectRuns;          /* 0x2C0 */
    u8 pad2C4[0x2D8 - 0x2C4];
    void *hitEffectModel;       /* 0x2D8 */
    u8 pad2DC[4];
} MGSMetalBody;

/* A ClutBlender. */
typedef struct MGSMetalBlender {
    u8 pad0[8];
    s32 table[3];               /* 0x08: entries of eight bytes */
    s32 index;                  /* 0x14 */
    s32 texture;                /* 0x18 */
    u8 pad1C;
    b8 ready;                 /* 0x1D */
    u8 pad1E[2];
} MGSMetalBlender;

/* The metal boss. Size 0x360. */
#ifdef __cplusplus
struct MGSMetalEntity : Entity {
#else
typedef struct MGSMetalEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    MGSMetalBody body;          /* 0x60 */
    MGSMetalBlender blender;    /* 0x340 */
#ifdef __cplusplus

    MGSMetalEntity();
    virtual ~MGSMetalEntity() throw();
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} MGSMetalEntity;
#endif

#endif
