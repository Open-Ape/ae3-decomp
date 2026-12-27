#ifndef GAME_COLLISION_VOLUME_KINDS_H
#define GAME_COLLISION_VOLUME_KINDS_H

/*
 * The attribute volumes: boxes and cylinders of a stage in which something happens to whoever is inside: water, lava, spikes, a
 * place where one falls out of the stage.
 *
 *     const AttrVolume *volume = attrVolumes_find(position);
 *     if (volume && volume->kind == VOLUME_LAVA) ...
 *
 * They come from sources: the file of the stage (StageAttrVolumes) and every AttrVolSwitchEntity, whose box changes its height
 * (a basin that fills). The detector is only made again when a source has changed.
 */

#include "game/collision/collision_detector.h"
#include "game/collision/stage_object.h"

enum VolumeKind {
    VOLUME_FALL = 0,            /* whoever is in it has fallen out of the stage */
    VOLUME_WATER = 1,           /* also a volume without a name of a kind, or with an unknown one */
    VOLUME_HOT_WATER = 2,
    VOLUME_ICE_WATER = 3,
    VOLUME_LAVA = 4,
    VOLUME_SPIKE = 5
};

struct AttrVolume {
    s32 kind;                   /* VolumeKind */
    f32 top;                    /* y of the upper side: the surface of the water */

    AttrVolume(s32 what, f32 y) : kind(what), top(y) {}
};

struct AttrVolumes;

/* What a source gets to enter its volumes: AttrVolumes_addBox and AttrVolumes_addCylinder take it. */
struct AttrVolumesEntry {
    AttrVolumes *volumes;
};

/* Something that enters volumes. */
struct AttrVolumeSource {
    virtual s32 hasChanged() = 0;                       /* 0x00: true or false; then all are entered again */
    virtual void addTo(AttrVolumesEntry *entry) = 0;    /* 0x04 */
    virtual ~AttrVolumeSource() {}                      /* 0x08, 0x0C */
};

/* The volumes in the file of the stage. They never change: entered once. */
struct StageAttrVolumes : AttrVolumeSource {
    StageLayout *layout;        /* 0x04 */
    bool entered;               /* 0x08 */

    virtual s32 hasChanged();
    virtual void addTo(AttrVolumesEntry *entry);
    virtual ~StageAttrVolumes() {}
};

struct AttrVolumeSourceList {
    AttrVolumeSource **first, **last, **limit;
};

struct AttrVolumes {
    CollisionDetector detector;     /* room for 48 volumes */
    BlockPool *pool;                /* 0x04: the AttrVolume of each */
    AttrVolumeSourceList sources;   /* 0x08 */
    bool changed;                   /* 0x14: a source is new */

    AttrVolumes();
};

extern "C" {
extern AttrVolumes *attrVolumes;

void attrVolumes_create();          /* when a stage is loaded */
void attrVolumes_destroy();
void attrVolumes_addSource(AttrVolumeSource *source);
void attrVolumes_removeSource(AttrVolumeSource *source);
void attrVolumes_update();          /* in every frame: makes the detector again if a source has changed */
void attrVolumes_draw();            /* for debugging */
/* The volume in which the point lies; 0: in none. If there are several, one of them. */
const AttrVolume *attrVolumes_find(u128 point);

/* For the sources. size: the whole edges of the box; for a cylinder x is the radius and y half its height. */
void AttrVolumes_addBox(AttrVolumesEntry *self, u128 center, const Matrix *axes, u128 size, s32 kind);
void AttrVolumes_addCylinder(AttrVolumesEntry *self, u128 center, const Matrix *axes, u128 size, s32 kind);
}

#endif
