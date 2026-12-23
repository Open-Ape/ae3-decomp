#ifndef GAME_ENTITY_GALLERYITEMENTITY_H
#define GAME_ENTITY_GALLERYITEMENTITY_H

#include "game/entity.h"

struct GalleryItemEntityModel {
    u8 pad00[0x30];
    u8 visible;
};

/* A thing in the gallery with up to three models; the ones that the player has not earned yet are hidden. 0xC0 bytes. */
struct GalleryItemEntity : Entity {
    u8 pad58[0x60 - 0x58];
    simd::Vector matrix[4];             /* 0x60: getMatrix gives it for every point */
    GalleryItemEntityModel *models[3];  /* 0xA0, or 0 */
    bool blinks;                        /* 0xAC */
    s32 blinkFrame;                     /* 0xB0: 0 to 60 */
    const void *itemMethods;            /* 0xB4: query("galleryItemIF") returns its address */
    GalleryItemEntity *itemOwner;       /* 0xB8: itself */

    GalleryItemEntity();
    virtual ~GalleryItemEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void preDraw();
    virtual void update();
};

#endif
