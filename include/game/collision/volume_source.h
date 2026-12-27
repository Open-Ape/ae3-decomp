#ifndef GAME_COLLISION_VOLUME_SOURCE_H
#define GAME_COLLISION_VOLUME_SOURCE_H

#include "game/types.h"

#ifdef __cplusplus

struct PlaceholderList;
struct VolumeWorld;

/*
 * Something that knows volumes: boxes and cylinders in the area with a meaning, such as water, lava or a place to fall down.
 * All volumes are in one collision world (0x006490C0). When a source has new ones, that world is emptied and every source enters
 * its volumes again (attrVolumes_update, in every frame at the end of update).
 *
 * attrVolumes_addSource adds a source, attrVolumes_removeSource takes it out. There are two kinds: PlaceholderVolumes, and one that belongs to the
 * objects "attr_vol_switch". C++ only; the names are not from the game. Table of virtual functions: 0x006AE6C8.
 */
struct VolumeSource {
    virtual bool hasNewVolumes() = 0;                   /* 0x00 */
    virtual void addVolumes(VolumeWorld *world) = 0;    /* 0x04 */
    virtual ~VolumeSource() {}                          /* 0x08, 0x0C */
};

/* The volumes that belong to the area itself: the placeholders whose name begins with "vol" (AttrVolumeReader_visit). */
struct PlaceholderVolumes : VolumeSource {
    PlaceholderList *placeholders;  /* 0x04: of the area, or 0 */
    bool added;                     /* 0x08: they have been entered; they do not change afterwards */

    PlaceholderVolumes() : placeholders(0), added(false) {}

    virtual bool hasNewVolumes();                       /* StageAttrVolumes_hasChanged */
    virtual void addVolumes(VolumeWorld *world);        /* StageAttrVolumes_addTo */
};

#endif

#endif
