#ifndef GAME_ENEMIES_PUPPET_H
#define GAME_ENEMIES_PUPPET_H

/*
 * Puppet (original name): the figure of an enemy. It has a model with a skeleton, stands somewhere in the world, looks in some
 * direction and plays motions. This is the part of it that the enemies use; the whole class is in game/models/puppet.h, and
 * whoever includes that one first gets it.
 */

#include "game/types.h"

#ifndef GAME_MODELS_PUPPET_H
#define GAME_MODELS_PUPPET_H

struct Puppet;
struct PuppetClip;              /* a line of a sequence of motions: motion and options */
struct AnimClip;                /* the same with pointers to the two texts */

/* The owner of a puppet can learn what its motions do. It stands in Puppet::listener. */
struct PuppetListener {
    /* The model got other motions. Bit 0: in layer 0, bit 1: in layer 1. */
    virtual void onMotionSet(Puppet *puppet, s32 layers);
    /* A motion came to its end or began again. */
    virtual void onMotionEnd(Puppet *puppet);
    /* A clip has been played as often or as long as its options say. */
    virtual void onClipEnd(Puppet *puppet);
    /* A signal from the options of a clip, split into words. */
    virtual void onSignal(Puppet *puppet, s32 count, const char **words);
};

struct Puppet {
    u8 pad00[0x0C];
    struct Entity *owner;       /* 0x0C */
    PuppetListener *listener;   /* 0x10: or 0 */
    u8 pad14[0x20 - 0x14];
    void *attributes;           /* 0x20: a table with a speed for some motions, or 0 */
    u8 pad24[0x30 - 0x24];
    simd::Vector offset;        /* 0x30: moves the model in its own space */
    simd::Vector position;      /* 0x40: in the world */
    simd::Vector direction;     /* 0x50: where it looks: level, of length 1 */
    simd::Vector targetDirection; /* 0x60 */
    simd::Vector up;            /* 0x70: of length 1; (0, 1, 0) for an upright figure */
    simd::Vector scale;         /* 0x80 */
    bool adaptsInterval;        /* 0x90: far away it moves only in every 2nd, 3rd or 4th frame */
    u8 pad91[0xA0 - 0x91];
    bool shown;                 /* 0xA0 */
    bool placesModel;           /* 0xA1: the model stands where the puppet is; false: the owner places the model */
    u8 padA2[0xAC - 0xA2];
    bool hasShadow;             /* 0xAC */
    u8 padAD[0xBC - 0xAD];
    bool playsEvents;           /* 0xBC: its motions make their sounds and effects */
    u8 padBD[0xC8 - 0xBD];
    f32 turnSpeed;              /* 0xC8: radians for each second */
    bool turns;                 /* 0xCC: turns towards targetDirection */
    u8 padCD[0xD4 - 0xCD];
    s32 zoneState;              /* 0xD4: 0: the zone of the stage where it stands is not in use now */
    u8 padD8[0x11D - 0xD8];
    bool stopped;               /* 0x11D: its motion in layer 0 stands still */
    u8 pad11E[0x176 - 0x11E];
    bool rests;                 /* 0x176: while nobody can see it, it is neither drawn nor worked out */
};                              /* 0x180 */

#endif

#endif
