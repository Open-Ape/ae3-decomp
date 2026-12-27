#ifndef GAME_ENTITY_MGSPLAYERENTITY_H
#define GAME_ENTITY_MGSPLAYERENTITY_H

#include "game/entity.h"

struct MGSPlayerEntity;
struct MGSPlayerBody;

/* A part of the player that query gives to other objects. */
typedef struct MGSPlayerPart {
    const void *vtable;
    struct MGSPlayerBody *body;
} MGSPlayerPart;

/* A weapon that can be selected. A limit of zero or less means without end. */
typedef struct MGSPlayerSlot {
    s16 amount, limit;
    b8 disabled;
} MGSPlayerSlot;

typedef struct MGSPlayerEffect {
    SimdVector matrix[4];
    u16 id, generation;         /* 0x40 */
    s32 kind;                   /* 0x44 */
} MGSPlayerEffect;

/* The figure itself with its model; the functions of its states get a pointer to this. */
typedef struct MGSPlayerBody {
    u8 pad0[0x40];
    SimdVector modelPosition; /* 0x40 */
    u8 pad50[0x180 - 0x50];
    MGSPlayerEffect effect;     /* 0x180 */
    MGSPlayerSlot slots[4];     /* 0x1D0 */
    u8 pad1E8[8];
    SimdOctaword motion;      /* 0x1F0 */
    SimdVector position;      /* 0x210 */
    SimdVector direction;     /* 0x220 */
    u8 pad230[0x30];
    SimdVector aim;           /* 0x260 */
    SimdVector vector270;     /* 0x270 */
    SimdVector vector280;     /* 0x280 */
    SimdVector climbBox[3];   /* 0x290: position, size, rotation; valid with canClimb */
    SimdVector fallBox[2];    /* 0x2C0: position, size; valid with canFall */
    SimdVector attackEnd;     /* 0x2E0: w is the power */
    SimdVector attackStart;   /* 0x2F0: w is the radius */
    u8 pad300[0xC0];
    SimdVector knockDirection; /* 0x3C0: the last hit */
    SimdVector knockPoint;    /* 0x3D0 */
    u8 pad3E0[0x290];
    u128 knockKind;             /* 0x670 */
    u8 pad680[0x40];
    s64 knockSerial;            /* 0x6C0 */
    s64 attackSerial;           /* 0x6C8 */
    f32 invincible;             /* 0x6D0: seconds */
    f32 speed;                  /* 0x6D4 */
    u8 pad6D8[0x16];
    s16 cameraDelay;            /* 0x6EE */
    s16 h6F0, h6F2;
    s32 flags;                  /* 0x6F4 */
    s32 i6F8;
    s32 debug;                  /* 0x6FC: 1 = other objects do not find the player, 2 and 4 = cannot be hit */
    s32 mode;                   /* 0x700 */
    s32 i704;
    s32 weapon;                 /* 0x708: index into slots */
    s32 health;                 /* 0x70C */
    void *line;                 /* 0x710: the line that shows where the player aims */
    s32 i714;
    u8 pad718[4];
    f32 stateTime;              /* 0x71C */
    u8 pad720[8];
    f32 stun;                   /* 0x728: seconds */
    f32 stateDuration;          /* 0x72C */
    f32 f730;
    u8 pad734[4];
    f32 height;                 /* 0x738: y of the ground below */
    u8 pad73C[4];
    void (*state)(struct MGSPlayerBody *); /* 0x740 */
    u8 pad744[8];
    f32 damage;                 /* 0x74C: of the last hit */
#ifndef VERSION_SCPS_15096
    f32 scale;                  /* 0x750: not in the Japanese version; everything behind it lies lower there */
#endif
    b8 canClimb, canFall;     /* 0x754 */
    b8 b756;
    b8 dead;                  /* 0x757 */
#ifndef VERSION_SCPS_15096
    b8 b758;                  /* not in the Japanese version */
#endif
    void *weaponModel;          /* 0x75C */
    void *secondModel;          /* 0x760 */
    struct MGSPlayerEntity *owner;     /* 0x764 */
    void *p768;
    s32 i76C, i770, i774, i778;
    s16 h77C, h77E;
    s32 buzzer;                 /* 0x780: frames */
} MGSPlayerBody;

/* The player in the MGS stages. Size 0x810, 0x800 in the Japanese version. */
#ifdef __cplusplus
struct MGSPlayerEntity : Entity {
#else
typedef struct MGSPlayerEntity {
    ENTITY_FIELDS
#endif
    MGSPlayerPart status;       /* 0x58 */
    MGSPlayerPart mover;        /* 0x60 */
    u8 pad68[0x70 - 0x68];
    MGSPlayerBody body;         /* 0x70 */
    s32 stage;                  /* 0x800; 0x7F0 in the Japanese version */
    u8 pad804[0x810 - 0x804];
#ifdef __cplusplus

    MGSPlayerEntity();
    virtual ~MGSPlayerEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} MGSPlayerEntity;
#endif

#endif
