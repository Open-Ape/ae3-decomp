#ifndef GAME_ENTITY_ATTRVOLSWITCHENTITY_H
#define GAME_ENTITY_ATTRVOLSWITCHENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct AttrVolSwitchEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} AttrVolSwitchEntityTransform;

/* What the object is made from. 0x1B0 bytes. */
typedef struct AttrVolSwitchEntitySettings {
    u8 pad000[0x20];
    void *handler;              /* 0x020 */
    u8 pad024[0x30 - 0x24];
    SimdOctaword name;        /* 0x030 */
    SimdOctaword f050;
    SimdOctaword model;       /* 0x070 */
    SimdOctaword animation;   /* 0x090, or empty */
    SimdOctaword top, bottom; /* 0x0B0: names of the two boxes */
    SimdOctaword levels[4];   /* 0x0F0: more boxes, or empty */
    b8 on;                    /* 0x170: begins with bottom */
    u8 pad171[0x1A0 - 0x171];
    f32 duration;               /* 0x1A0: time from one box to the next */
    u8 pad1A4[0x1B0 - 0x1A4];
} AttrVolSwitchEntitySettings;

/* What the handler gets. */
typedef struct AttrVolSwitchEntityModel {
    SimdVector position, direction;
    void *model;
} AttrVolSwitchEntityModel;

/* A volume with an attribute, for example water, that changes between boxes. 0x650 bytes. */
#ifdef __cplusplus
struct AttrVolSwitchEntity : Entity {
#else
typedef struct AttrVolSwitchEntity {
    ENTITY_FIELDS
#endif
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x58 */
#else
    u8 trigger[0x18];
#endif
    struct AttrVolSwitchEntity *owner;         /* 0x70: itself */
    u8 pad74[0x80 - 0x74];
    AttrVolSwitchEntitySettings settings; /* 0x80 */
    void *model;                        /* 0x230 */
    u8 pad234[0x240 - 0x234];
    AttrVolSwitchEntityModel modelData; /* 0x240 */
    f32 time;                           /* 0x270 */
    u8 pad274[0x280 - 0x274];
#ifdef __cplusplus
    simd::Vector f280[4], f2C0[4];      /* matrices */
#else
    u8 f280[0x40];
    u8 f2C0[0x40];
#endif
    AttrVolSwitchEntityTransform top, bottom; /* 0x300 */
    AttrVolSwitchEntityTransform *now, *before; /* 0x3E0: the box it goes to and the one it comes from */
    u8 pad3E8[0x3F0 - 0x3E8];
    AttrVolSwitchEntityTransform current; /* 0x3F0 */
    s32 handle[2];                      /* 0x460: EntityHandle */
    void *states;                       /* 0x468: state machine, VStop at first */
    void *volume;                       /* 0x46C: its box moves with time */
    f32 f470;
    b8 f474;
    s32 messages[2];                    /* 0x478: query("MessagePipe") */
    AttrVolSwitchEntityTransform levels[4]; /* 0x480 */
    s32 levelCount;                     /* 0x640 */
    s32 level;                          /* 0x644: message "inc" */
    u8 pad648[0x650 - 0x648];
#ifdef __cplusplus

    AttrVolSwitchEntity();
    virtual ~AttrVolSwitchEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} AttrVolSwitchEntity;
#endif

#endif
