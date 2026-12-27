#ifndef GAME_ENTITY_MGSGENERATORENTITY_H
#define GAME_ENTITY_MGSGENERATORENTITY_H

#include "game/entity.h"

#ifdef __cplusplus
/* A handle to an object that the generator created. */
struct MGSGeneratorSlot {
    Entity *object;
    s32 id;

    MGSGeneratorSlot() : object(0) {}
    ~MGSGeneratorSlot() throw();
};
#endif

/* The boxes that the player can touch and the place that belongs to each. */
typedef struct MGSGeneratorAreas {
    SimdVector places[16];    /* 0x00 */
    void *boxes[16];            /* 0x100 */
    s32 count;                  /* 0x140 */
    s32 touched;                /* 0x144: the box that the player touched last */
} MGSGeneratorAreas;

/* Creates new enemies at the place of the box that the player touched last, while the state of the alarm (mgsStage_getAlertState) is 2. Size 0x1C0. */
#ifdef __cplusplus
struct MGSGeneratorEntity : Entity {
#else
typedef struct MGSGeneratorEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    MGSGeneratorAreas areas;    /* 0x60 */
    SimdOctaword *names;        /* 0x1B0: what to create in each slot */
    s32 count;                  /* 0x1B4: of names and slots */
    struct MGSGeneratorSlot *slots;    /* 0x1B8 */
    f32 delay;                  /* 0x1BC: seconds until the next one may be created */
#ifdef __cplusplus

    MGSGeneratorEntity();
    virtual ~MGSGeneratorEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};
#else
} MGSGeneratorEntity;
#endif

#endif
