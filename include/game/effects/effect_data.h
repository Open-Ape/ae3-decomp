#ifndef GAME_EFFECTS_EFFECT_DATA_H
#define GAME_EFFECTS_EFFECT_DATA_H

/*
 * The descriptions of all effects. An effect ("EffObject" in the files) has a name, settings for the whole effect (EfxCommon)
 * and a list of elements, which make the particles (element.h). It is read from an XML text (.efx) by an EfxReader and then
 * lies in the EfxLibrary, where it is found by its name. What plays is a RunningEffect (emitter.h), made from a description.
 */

#include "game/effects/element.h"
#include "game/effects/list.h"
#include "game/collision/geometry.h"

/* Where an effect stands: its axes and its position, and separately its size. */
struct EffectPlacement {
    Matrix matrix;          /* 0x00: without the size */
    simd::Vector scale;     /* 0x40 */

    EffectPlacement() {}
    /* Takes a matrix apart that may also contain a size. */
    EffectPlacement(const Matrix &from);
    /* The y axis of the effect goes along the direction. */
    EffectPlacement(u128 position, simd::Vector direction, u128 scale);
};

/* sizeof is 0x50. */

/* What the effects editor showed around the effect. The game reads these settings and, as far as known, does not use them. */
struct EfxDevInfo : ParameterSet {
    f32 backgroundRed, backgroundGreen, backgroundBlue;     /* 0x08: "BgColorR" ...: 0 to 1 */
    u8 showBackground;      /* 0x14: "DispBG" */
    u8 showGrid;            /* 0x15: "DispGrid" */
    u8 showCenter;          /* 0x16: "DispCenter" */
    u8 showBounds;          /* 0x17: "DispBound" */

    EfxDevInfo();
    virtual ~EfxDevInfo() {}
};

/* What an effect does when one round is over (EfxCommon::loopBehavior, used by RunningEffect_endRound). */
enum LoopBehavior {
    LOOP_OVERLAPS = 0,  /* the next round begins at once and the old elements go on; the last round ends when none is left */
    LOOP_CUTS = 1,      /* the next round or the end comes at once, and the elements disappear */
    LOOP_WAITS = 2      /* the next round or the end comes when no element is left */
};

/* A number that has a value before the settings are registered. */
struct Preset {
    f32 value;
    Preset(const f32 v) : value(v) {}
};

/* The settings that count for the whole effect. Times are in seconds. */
struct EfxCommon : ParameterSet {
    TimeVector scale;       /* 0x10: "Scale": its size, on top of the size it is started with */
    TimeFloat tracker;      /* 0x70: "Tracker": how fast its time runs (1 is normal), over its own duration */
    Preset boundingRadius;  /* 0x88: "BndSphere": the sphere that decides whether it can be seen */
    Preset boundingHeight;  /* 0x8C: "BndOffsY": how far the center of the sphere lies above the effect */
    f32 totalTime;          /* 0x90: "TotalTime": the length of one round; 60 fields if not given */
    f32 quantize;           /* 0x94: "Quantize": it is drawn in steps of this many fields; 0: smoothly */
    f32 lodThreshold;       /* 0x98: "LodThre": below this share of the screen it makes fewer particles, 0 to 1 */
    f32 loops;              /* 0x9C: "Loop": the number of rounds; 0: without an end */
    u8 loopBehavior;        /* 0xA0: "LoopBehav": see LoopBehavior. "ForceTerm" writes to the same byte */
    u8 dynamic;             /* 0xA1: "Dynamic": purpose unknown */
    u8 forceFront;          /* 0xA2: "ForceFront": the effect always faces the camera */

    EfxCommon();
    virtual ~EfxCommon() {}
};

/* Where an effect came from; the effects of a group are removed together. effectGroup_ofName finds the group by the name of the
 * pack. */
enum EffectGroup {
    EFFECTS_STATIC = 0,     /* "static": for the whole game */
    EFFECTS_AREA = 1,       /* of the stage; also packs with any other name */
    EFFECTS_COSTUME_NORMAL = 2, /* "costume_nrm" */
    EFFECTS_COSTUME = 3,    /* "costume" */
    EFFECTS_SINGLE = 5,     /* loaded as a single file (effects_loadFile) */
    EFFECTS_ALL = -1        /* only for EfxLibrary_removeGroup */
};

extern "C" void ElementList_destruct(struct ElementList *self);   /* also deletes the elements */

/* The elements of an effect in the order of their birth times. */
struct ElementList : List<Element *> {
    void add(Element *element);
    Element *find(const simd::Octaword &name);
    s32 load();
};

struct EffObject;

typedef List<EffObject *> EffObjectList;

struct EffObject {
    simd::Octaword name;    /* 0x00 */
    EfxDevInfo devInfo;     /* 0x20 */
    EfxCommon common;       /* 0x40 */
    s32 version;            /* 0xF0: of the file: 104 is "1.04" */
    s32 group;              /* 0xF4: EffectGroup */
    ElementList *elements;  /* 0xF8 */

    EffObject(s32 group);
    ~EffObject();
};

/* sizeof is 0x100. */

/* A list of folders in which files are looked for; its functions are 0016EE20 to 0016F0D8, in the area system. */
struct SearchPath {
    void *folders;
};

extern "C" void EfxLibrary_construct(struct EfxLibrary *self);

/* All descriptions, and where the files of effects and of their textures lie. */
struct EfxLibrary {
    struct Contents {
        SearchPath effectPath;          /* 0x00 */
        SearchPath texturePath;         /* 0x04 */
        EffObjectList effects;          /* 0x08 */
    } *contents;

    EfxLibrary() { EfxLibrary_construct(this); }
    ~EfxLibrary();
};

/* What the effects need from the rest of the game: memory, and the device that draws them. */
struct EffectHost {
    /* What draws the effects and makes their textures. */
    virtual struct EffectGraphics *graphics();
    /* How many bytes the heap for running effects gets. */
    virtual s32 heapSize();
    virtual void *allocate(s32 size);
    virtual void release(void *block);
};

/* The 128 slots for the effects that play (RunningEffects_play and following). */
struct RunningEffects;

extern "C" {
/* True if the effects may be drawn (effects_setEnabled). */
extern u8 effects_enabled;
/* True while they stand still and are not drawn: the screen of the radio sets it (effects_setHidden). */
extern u8 effects_hidden;
/* True if only those effects move that have their own permission to do so (effects_setPaused). */
extern u8 effects_paused;
extern u8 effects_running;              /* between effects_start and effects_stop */
extern s32 effects_playingCount;        /* how many of the 128 slots are in use */
extern s32 effects_elementCount;        /* how many elements they have at work */
extern s32 effects_particleCount;       /* and how many particles are in the air */
extern EffectHost *effects_host;
extern EffectGraphics *effects_graphics;
extern EfxLibrary *effects_library;
extern RunningEffects *effects_slots;
extern EffObject *effects_empty;        /* a description without a name and without elements */
extern f32 effects_secondsPerField;     /* 1/60, or 1/50 on PAL */

/* Once, when the game starts: takes memory from the host and prepares everything. EFFECT_FAILED if there is none. */
s32 effects_start(EffectHost *host);
s32 effects_stop();

/* Builds a matrix at the position whose y axis is the direction; the turn around this axis is not defined. The direction has
 * to have the length 1. */
void Matrix_fromYAxis(Matrix *self, simd::Vector direction, u128 position);
void EffectPlacement_setMatrix(EffectPlacement *self, const Matrix *from);
/* The matrix with the size in it, for drawing. */
void EffectPlacement_getMatrix(const EffectPlacement *self, Matrix *out);

void EfxDevInfo_setDefaults(EfxDevInfo *self);

u32 EffObject_elementCount(EffObject *self);
/* Takes the element over and puts it behind all that begin earlier or at the same time. */
void EffObject_addElement(EffObject *self, Element *element);
/* The element with this number, from 0 to the count - 1. */
Element *EffObject_getElement(EffObject *self, s32 number);
Element *EffObject_findElement(EffObject *self, const simd::Octaword *name);
/* Makes the element with this number for a playing effect; 0 if it is masked or memory is missing. */
RunningElement *EffObject_startElement(EffObject *self, RunningEffect *effect, s32 number);
/* Reads the whole description from an XML text in memory and loads the textures; EFFECT_FAILED if something is wrong. */
s32 EffObject_parse(EffObject *self, const char *text, s32 size);
s32 EffObject_readCommon(EffObject *self, const simd::Octaword *name, ParameterText *text);

/* A description without elements, for a running effect that does nothing. */
EffObject *EfxLibrary_getEmpty(EfxLibrary *self);
/* Reads a description and adds it; 0 if the text is no good. */
EffObject *EfxLibrary_add(EfxLibrary *self, const char *text, s32 size, s32 group);
EffObject *EfxLibrary_addUnnamed(EfxLibrary *self);
s32 EfxLibrary_remove(EfxLibrary *self, EffObject *effect);
u32 EfxLibrary_count(EfxLibrary *self);
/* Deletes all descriptions. */
s32 EfxLibrary_clear(EfxLibrary *self);
/* Deletes all descriptions of an EffectGroup. */
s32 EfxLibrary_removeGroup(EfxLibrary *self, s32 group);
/* The description with this name or 0. */
EffObject *EfxLibrary_find(EfxLibrary *self, const simd::Octaword *name);
SearchPath *EfxLibrary_effectPath(EfxLibrary *self);
SearchPath *EfxLibrary_texturePath(EfxLibrary *self);

/* "1.04" as 104. */
s32 efx_parseVersion(const char *text);
}

#endif
