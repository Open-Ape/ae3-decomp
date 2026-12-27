#ifndef GAME_ENTITY_AREACAMERAENTITY_H
#define GAME_ENTITY_AREACAMERAENTITY_H

#include "game/entity.h"

/* The virtual table is in the data of the game. */
#pragma interface

/* The entry of the area cameras in the list of all cameras. */
typedef struct AreaCameraLink {
    void *methods;
    const char *label;
    s32 priority;
    void *owner;
    s32 f10;
} AreaCameraLink;

/* The cameras of the areas: preDraw enters the shapes of all areas for hit tests, onTouch notes the one that the player
 * is in. */
#ifdef __cplusplus
struct AreaCameraEntity : Entity {
#else
typedef struct AreaCameraEntity {
    ENTITY_FIELDS
#endif
    AreaCameraLink link;        /* 0x58 */
    u8 pad6C[0x70 - 0x6C];
#ifdef __cplusplus

    AreaCameraEntity();
    virtual ~AreaCameraEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} AreaCameraEntity;
#endif
                             /* 0x70 */

#endif
