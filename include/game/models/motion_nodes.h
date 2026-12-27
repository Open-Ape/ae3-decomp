#ifndef GAME_MODELS_MOTION_NODES_H
#define GAME_MODELS_MOTION_NODES_H

/*
 * Motions and what belongs to them. Three things share this file:
 *
 *   MotionTable        all motions that are loaded, by name and by number. The packages of a stage add motion files (section
 *                      "i3m") and the events of motions (section "anx"). Everything that plays a motion keeps its number.
 *   MotionEventSlots   plays the sounds ("SE") and effects ("EFFECT") that stand in the events of a motion, and remembers those
 *                      that go on. A puppet, a moving platform and a switch each have one.
 *   MonkeyPacks        loads single monkeys with their models and motions for the menus and mini games.
 *
 *     MotionTable *motions = getMotionTable();
 *     s32 motion = MotionTable_find(motions, &name);          -1 if it is not loaded
 *     I3dMotionHandle view = I3dMotionHandle_construct(motion);   to read postures from it (i3d.h)
 *     motionEvents_play(motion, time, span, model, 3, 0, slots);  once in each frame
 *
 * Only MotNodeStruct is an original name. Times are seconds, but the events count in 60ths of a second.
 */

#include "game/types.h"
#include "game/models/i3d.h"

struct Model;               /* a drawn object of a scene */
struct Puppet;              /* game/models/puppet.h */
struct Scene;
struct MotionInfo;
struct MotionEventFilter;

/* The std::vector of the game. */
template <class T> struct MotionVector {
    T *start, *finish, *limit;

    u32 size() const { return u32(finish - start); }
    T &operator[](u32 i) { return *(start + i); }
};

extern "C" void *operator_new(u32 size) throw();   /* operator new */

/* ------------------------------------------------ Events of a motion ------------------------------------------------ */

/* A value with its name: a property of a motion or an argument of an event. Values are texts, numbers too. */
struct MotionProperty {
    u128 name;                  /* 0x00: up to 15 letters: "NAME", "VOLUME" */
    simd::Octaword value;       /* 0x10 */
};                              /* 0x30 */

/* Something that happens in a motion. Its arguments follow directly, then comes the next event. */
struct MotionEvent {
    u128 kind;                  /* 0x00: "SE", "EFFECT" or one that the owner of the motion looks for */
    f32 start;                  /* 0x10: 60ths of a second from the begin of the motion */
    f32 end;                    /* 0x14: negative: it has no length, only a begin */
    s32 argumentCount;          /* 0x18 */
    s32 unknown_1C;
};                              /* 0x20 */

/* All events of one motion in an "anx" section: this, the properties of the motion, the events. */
struct MotionEventsHeader {
    simd::Octaword motion;      /* 0x00: the name of the motion */
    s32 propertyCount;          /* 0x20 */
    s32 eventCount;             /* 0x24 */
    s32 unknown_28[2];
};                              /* 0x30 */

/* The three parts of the events of one motion. All 0: it has none. */
struct MotionEvents {
    MotionEventsHeader *header; /* 0x00 */
    MotionProperty *properties; /* 0x04 */
    MotionEvent *first;         /* 0x08 */
};

/* The begin of an "anx" section. The events of the motions follow, each with a MotionEventsHeader. */
struct MotionEventsFile {
    s32 unknown_00;
    s32 motionCount;            /* 0x04 */
    s32 unknown_08[2];
};                              /* 0x10 */

/* MotionTable_visitEvents calls one of these for each event. The functions of the class itself do nothing. */
struct MotionEventReceiver {
    virtual void onBegin(MotionEvent *event, MotionProperty *arguments) throw();    /* 0x00: the event begins in this span */
    virtual void onEnd(MotionEvent *event, MotionProperty *arguments) throw();      /* 0x04: it ends in this span */
    virtual void onInside(MotionEvent *event, MotionProperty *arguments) throw();   /* 0x08: it has begun before and goes on */
};

/* -------------------------------------------------- Table of motions -------------------------------------------------- */

/* The names of the nodes that a motion moves: track i is for the node names[i]. Motions with the same names share one. */
struct MotNodeStruct {
    s32 count;                  /* 0x00 */
    s32 capacity;               /* 0x04 */
    simd::Octaword *names;      /* 0x08 */
    s32 users;                  /* 0x0C: so many motions have it */

    static void *operator new(u32 size) { return operator_new(size); }
    MotNodeStruct() : count(0), capacity(0), names(0), users(0) {}
    void reserve(int capacity);
};                              /* 0x10 */

typedef MotionVector<MotNodeStruct *> MotNodeLists;

/* Where the data of a motion comes from. */
enum MotionKind {
    MOTION_FILE = 0,            /* it is in memory as a whole */
    MOTION_STREAM = 1           /* it is read while it plays */
};

/* One motion. */
struct MotionInfo {
    simd::Octaword name;        /* 0x00 */
    u8 unknown_20;              /* 0x20: 1 in all of them, nothing here reads it */
    u8 kind;                    /* 0x21: MotionKind */
    u16 stream;                 /* 0x22: MOTION_STREAM: the number of the stream */
    void *data;                 /* 0x24: MOTION_FILE: the file */
    MotionEvents events;        /* 0x28 */
    MotNodeStruct *nodes;       /* 0x34 */
};                              /* 0x38 */

/* Memory for things of one size (MemoryPool_construct makes it, MemoryPool_allocate takes one, MemoryPool_free gives it back). */
struct MotionPool {
    s32 size;                   /* 0x00: bytes for each */
    s32 countInBlock;           /* 0x04 */
    void *blocks;               /* 0x08 */
    s32 unknown_0C;
};

/* All motions: from names to numbers and from numbers to MotionInfo. */
struct MotionMap {
    struct Entry {
        s32 number;             /* 0x00 */
        MotionInfo *info;       /* 0x04 */
        s32 unknown_08[2];
        simd::Octaword name;    /* 0x10 */
    };                          /* 0x30 */

    struct Numbers {
        Entry **entries;        /* 0x00 (0x14): by number, 0 if the number is free */
        s32 *free;              /* 0x04 (0x18): from place `used` on: the numbers that are free */
        s32 used;               /* 0x08 (0x1C) */
        s32 limit;              /* 0x0C (0x20): 512 */
    };

    void *names;                /* 0x00: hash table from names to entries */
    MotionPool entryPool;       /* 0x04 */
    Numbers numbers;            /* 0x14 */
    MotionPool infoPool;        /* 0x24 */
    MotNodeLists *nodeLists;    /* 0x34: every list of nodes once */
};                              /* 0x38 */

struct MotionTable {
    MotionMap *map;
};

/* ------------------------------------------------ Sounds and effects ------------------------------------------------ */

/* The arguments of an event "SE". */
struct SoundEvent {
    simd::Octaword name;        /* 0x00: NAME: of the sound */
    f32 volume;                 /* 0x20: VOLUME: 1 if it is not given */

    SoundEvent() : volume(1.0f) {}
};                              /* 0x30 */

/* What an effect does when its event is over. RELEASE: "kill" or anything else. */
enum EffectRelease {
    EFFECT_ONESHOT = 1,         /* "oneshot", also without RELEASE: it comes to its end by itself */
    EFFECT_KILL = 3             /* "kill": it is removed */
};

/* The arguments of an event "EFFECT". EffectEvent_read fills the texts, EffectEvent_resolve the rest. */
struct EffectEvent {
    simd::Octaword name;        /* 0x00: NAME: of the effect */
    simd::Octaword mark;        /* 0x20: MARK: a mark of the model if it begins with "mark_", otherwise a node of the skeleton */
    simd::Octaword release;     /* 0x40: RELEASE */
    simd::Octaword angles;      /* 0x60: ROT: three angles in degrees with blanks between them */
    simd::Octaword applyRotation; /* 0x80: APPLY_ROT: "0" or "1" */
    bool onNode;                /* 0xA0: mark is a node */
    s32 place;                  /* 0xA4: number of the node or mark */
    s32 atEnd;                  /* 0xA8: EffectRelease */
    bool turns;                 /* 0xAC: the effect takes over the rotation of its node; false: only the position */
    simd::Vector rotation;      /* 0xB0: angles in radians */

    EffectEvent() throw();
};                              /* 0xC0 */

/* An effect that has been started. The serial tells it from a later one with the same number. */
struct EffectHandle {
    s16 number, serial;         /* -1: none */

    EffectHandle() {}
    enum None { NONE };
    EffectHandle(None) : number(-1), serial(-1) {}
};

struct SoundSlot {
    s32 sound;                  /* 0x00: handle of the sound */
    MotionEvent *event;         /* 0x04: the event that has started it, 0: none */
    SoundEvent arguments;       /* 0x10 */

    SoundSlot() : sound(0), event(0) {}
};                              /* 0x40 */

struct EffectSlot {
    EffectHandle effect;        /* 0x00 */
    MotionEvent *event;         /* 0x04 */
    EffectEvent arguments;      /* 0x10 */

    EffectSlot() : effect(EffectHandle::NONE), event(0) {}
};                              /* 0xD0 */

/*
 * The sounds and effects of motion events that go on. Without slots an event can only be started; with them a sound stops
 * soon after its event is over, and an effect follows its node in every frame and ends soon after the event. Reserve room for
 * both kinds: without a free slot an event is not played.
 */
struct MotionEventSlots {
    EffectSlot *effects;        /* 0x00 */
    s32 effectCount;            /* 0x04 */
    SoundSlot *sounds;          /* 0x08 */
    s32 soundCount;             /* 0x0C */

    MotionEventSlots() : effects(0), effectCount(0), sounds(0), soundCount(0) {}
    ~MotionEventSlots() throw();
};                              /* 0x10 */

/* Can refuse or change events before they are played. The functions of the class itself allow all. */
struct MotionEventFilter {
    virtual s32 allowsSound(MotionEvent *event, SoundEvent *arguments) throw();     /* 0x00 */
    virtual s32 allowsEffect(MotionEvent *event, EffectEvent *arguments) throw();   /* 0x04 */
};

/* Which events motionEvents_play plays. */
enum MotionEventKinds {
    MOTION_EVENT_SOUNDS = 1,    /* "SE" */
    MOTION_EVENT_EFFECTS = 2    /* "EFFECT" */
};

/* The receiver of motionEvents_play: plays the events that it gets. Its vtable is that of a MotionEventReceiver. */
struct MotionEventPlayer {
    const void **vtable;
    Model *model;               /* 0x04: where the sounds and effects are */
    s32 kinds;                  /* 0x08: MotionEventKinds */
    MotionEventFilter *filter;  /* 0x0C */
    MotionEventSlots *slots;    /* 0x10: or 0 */

    MotionEventPlayer(Model *model, s32 kinds, MotionEventFilter *filter, MotionEventSlots *slots);
};

/* ------------------------------------------------- Packs of monkeys ------------------------------------------------- */

/* The file from which MonkeyPacks loads. */
enum MonkeyPackFile {
    MONKEY_PACKS_LITE = 0,      /* etc/monkeybook/mpack_lite.dat: mini games, fortune, cinema */
    MONKEY_PACKS_BOOK = 1       /* etc/monkeybook/mpack_book.dat: the monkey book */
};

enum { MONKEY_PACKS_LIMIT = 16 };

/*
 * Loads monkeys one by one while a menu or mini game runs. A pack has the models of one monkey (the body first, then what
 * hangs on it), its textures and motions.
 *
 *   MonkeyPacks_open(packs, MONKEY_PACKS_LITE, 4);
 *   s32 slot = MonkeyPacks_request(packs, monkey);      goes on in the background
 *   MonkeyPacks_isLoaded(packs, slot, false)            until it is true, or with true to wait
 *   MonkeyPacks_createPuppet(packs, slot, &scene);
 *   MonkeyPacks_release(packs, slot); MonkeyPacks_close(packs);
 */
struct MonkeyPacks {
    s32 loader;                 /* 0x00: number of the loader, one of four in the game */
    s32 count;                  /* 0x04: slots in use, up to 16. 0: not open */
    s32 monkeys[MONKEY_PACKS_LIMIT];    /* 0x08: the monkey in each slot (number in the list of all monkeys), -1: free */
    Model *models[MONKEY_PACKS_LIMIT];  /* 0x48: MonkeyPacks_createModel */
    Puppet *puppets[MONKEY_PACKS_LIMIT]; /* 0x88: MonkeyPacks_createPuppet */
};                              /* 0xC8 */

extern "C" {
/* --- Motions --- */
MotionTable *getMotionTable() throw();
/* Returns the number of the new motion, or of the one with this name that is there already. -1: not a motion file. */
s32 MotionTable_add(MotionTable *self, const simd::Octaword *name, void *data) throw();
/* A motion whose data comes from a stream while it plays. */
s32 MotionTable_addStream(MotionTable *self, const simd::Octaword *name, s32 stream) throw();
/* Sets the events of all motions in the section that are there and have none yet. */
void MotionTable_addEvents(MotionTable *self, MotionEventsFile *file) throw();
/* data: removes it only if it was made from this file; 0: in any case. */
void MotionTable_remove(MotionTable *self, const simd::Octaword *name, void *data) throw();
void MotionTable_removeNumber(MotionTable *self, s32 motion) throw();
/* The number of a motion, -1 if there is none with this name. All functions below take such a number and do not check it. */
s32 MotionTable_find(MotionTable *self, const simd::Octaword *name) throw();
const simd::Octaword *MotionTable_getName(MotionTable *self, u32 motion) throw();
const char *MotionTable_getNameText(MotionTable *self, u32 motion) throw();
/* The value of a property of the motion, 0 if it has none with this name. */
const simd::Octaword *MotionTable_findProperty(MotionTable *self, s32 motion, u128 name) throw();
s32 MotionTable_getEventCount(MotionTable *self, s32 motion) throw();
/* Returns 0 if there is no event with this place. The time it takes grows with the place. */
s32 MotionTable_getEvent(MotionTable *self, s32 motion, s32 index, MotionEvent **event, MotionProperty **arguments) throw();
/* Calls the receiver for every event between time and time + span, in seconds. */
void MotionTable_visitEvents(MotionTable *self, s32 motion, MotionEventReceiver *receiver, f32 time, f32 span) throw();

/* --- Sounds and effects of a motion --- */
/* Plays what stands in the motion between time and time + span (negative: before time), in seconds. model: where they are;
 * kinds: MotionEventKinds; filter and slots may be 0. */
void motionEvents_play(u32 motion, f32 time, f32 span, Model *model, s32 kinds, MotionEventFilter *filter,
                       MotionEventSlots *slots) throw();
/* Plays an event if it is a sound or an effect and the player is to play these. */
void MotionEventPlayer_play(MotionEventPlayer *self, MotionEvent *event, const MotionProperty *arguments);
void MotionEventSlots_destruct(MotionEventSlots *self);
/* Room for so many at once. Does nothing if there is a list already. */
void MotionEventSlots_reserveEffects(MotionEventSlots *self, u32 count);
void MotionEventSlots_reserveSounds(MotionEventSlots *self, u32 count);
/* Frees the lists, but does not clear the pointers: only for the end. */
void MotionEventSlots_freeEffects(MotionEventSlots *self) throw();
void MotionEventSlots_freeSounds(MotionEventSlots *self) throw();

/* --- Packs of monkeys. The memory of a new MonkeyPacks must have count 0 and -1 in monkeys. --- */
void MonkeyPacks_destruct(MonkeyPacks *self);
void MonkeyPacks_open(MonkeyPacks *self, s32 file, s32 count);
void MonkeyPacks_close(MonkeyPacks *self);
/* Returns the slot, -1 if none is free. */
s32 MonkeyPacks_request(MonkeyPacks *self, s32 monkey);
/* Also deletes the model and the puppet of the slot. */
void MonkeyPacks_release(MonkeyPacks *self, s32 slot);
/* waits: does not return before it is loaded. */
s32 MonkeyPacks_isLoaded(MonkeyPacks *self, s32 slot, u8 waits);
/* The motion with this place in the pack, an empty name if there is none. */
simd::Octaword MonkeyPacks_getMotionName(MonkeyPacks *self, s32 slot, s32 index);
/* The monkey as a drawn object without a puppet, in the origin of the scene. 0 if it is not loaded. */
Model *MonkeyPacks_createModel(MonkeyPacks *self, s32 slot, const simd::Octaword &scene);
Model *MonkeyPacks_getModel(MonkeyPacks *self, s32 slot);
/* As a puppet, in the origin. 0 if it is not loaded, or if its model is not named like one of an ape or a boss. */
Puppet *MonkeyPacks_createPuppet(MonkeyPacks *self, s32 slot, const simd::Octaword &scene);
Puppet *MonkeyPacks_getPuppet(MonkeyPacks *self, s32 slot);
void MonkeyPacks_deletePuppet(MonkeyPacks *self, s32 slot);
/* A second puppet that belongs to the caller. */
Puppet *MonkeyPacks_makePuppet(MonkeyPacks *self, s32 slot, const simd::Octaword &scene);
/* The first file of kind "ipc" and "xml" in the pack; 0 if it is not loaded. The monkey book reads its camera from the xml. */
void *MonkeyPacks_getIpcData(MonkeyPacks *self, s32 slot);
void *MonkeyPacks_getXmlData(MonkeyPacks *self, s32 slot);
s32 MonkeyPacks_getXmlSize(MonkeyPacks *self, s32 slot);
}

#endif
