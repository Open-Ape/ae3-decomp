#ifndef GAME_ENTITY_GALLERYITEMENTITY_H
#define GAME_ENTITY_GALLERYITEMENTITY_H

#include "game/entity.h"

typedef struct GalleryItemEntityModel {
    u8 pad00[0x30];
    u8 visible;
} GalleryItemEntityModel;

/* A thing in the gallery with up to three models; the ones that the player has not earned yet are hidden. 0xC0 bytes. */
#ifdef __cplusplus
struct GalleryItemEntity : Entity {
#else
typedef struct GalleryItemEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdVector matrix[4];               /* 0x60: getMatrix gives it for every point */
    GalleryItemEntityModel *models[3];  /* 0xA0, or 0 */
    b8 blinks;                          /* 0xAC */
    u8 padAD[0xB0 - 0xAD];
    s32 blinkFrame;                     /* 0xB0: 0 to 60 */
    const void *itemMethods;            /* 0xB4: query("galleryItemIF") returns its address */
    struct GalleryItemEntity *itemOwner;       /* 0xB8: itself */
    u8 padBC[0xC0 - 0xBC];
#ifdef __cplusplus

    GalleryItemEntity();
    virtual ~GalleryItemEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void preDraw();
    virtual void update();
};
#else
} GalleryItemEntity;
#endif

#endif
