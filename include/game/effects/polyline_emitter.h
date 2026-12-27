#ifndef GAME_EFFECTS_POLYLINE_EMITTER_H
#define GAME_EFFECTS_POLYLINE_EMITTER_H

/*
 * The emitter whose particles are lines: each particle remembers the last places where it has been and draws a band through
 * them, from where it is now back to where it was. For trails, streaks and the like.
 */

#include "game/effects/particle.h"

/* What a line has on top of EmitterSettings. "PtColor1" of the EmitterSettings is the color of its front end, "PtSize" the width
 * and "PtRotZ" the turn of the band around its own direction. */
struct PolylineSettings : ParameterSet {
    /* The values before the settings are registered. */
    struct One {
        u8 value;
        One() : value(1) {}
    };
    struct Zero {
        u8 value;
        Zero() : value(0) {}
    };

    TimeVector secondColor;     /* 0x10: "PtColor2": of the far end */
    One history;                /* 0x70: "PtHistory": of how many parts the line is, 1 to 64 */
    Zero historyStep;           /* 0x71: "PtHistStep": how many fields are left out between two places, 0 to 99 */
    One divisions;              /* 0x72: "PtHistDiv": quads between two places, 1 to 16; from 2 on the line is a curve */
    u8 moveWhole;               /* 0x73: "PtMoveWhole": a switch that nothing in the game reads */
    u8 directional;             /* 0x74: "PtDirectional": the band has the direction of the particle; otherwise it faces the
                                 * camera */

    PolylineSettings();
    virtual ~PolylineSettings() {}
};

/* sizeof is 0x80. */

typedef EmitterParts<PolylineSettings> PolylineEmitterParts;

static inline PolylineSettings *settingsOf(PolylineEmitter *emitter) { return &((PolylineEmitterParts *)emitter)->own; }
static inline const PolylineSettings *settingsOf(const PolylineEmitter *emitter)
{
    return &((const PolylineEmitterParts *)emitter)->own;
}

/* One remembered place. What the two vectors are depends on "PtDirectional". */
struct PolylinePlace {
    simd::Vector first;         /* 0x00: switched on: one edge of the band; off: its middle */
    simd::Vector second;        /* 0x10: switched on: the other edge; off: x is half the width, y the turn in radians */
};

/*
 * The places are a ring of history + 1 entries. The entry `newest` is written again each time the particle is drawn, so the
 * line always begins at the particle; it is kept and the next one is begun after every historyStep + 1 fields.
 */
struct PolylineParticle : BaseParticle {
    ParticleColor secondColor;  /* 0x140 */
    s32 recorded;               /* 0x170: how many places were begun since the birth; the line has at most this many parts */
    u8 history;                 /* 0x174: from the settings, as historyStep and divisions */
    u8 newest;                  /* 0x175: number of the present place */
    u8 historyStep;             /* 0x176 */
    u8 fieldsLeft;              /* 0x177: until the next place is begun */
    u8 stepped;                 /* 0x178: 1 if it has moved since it was drawn last; in a pause no place is added */
    u8 divisions;               /* 0x179 */
    PolylinePlace *places;      /* 0x17C: 0 if there was no memory: is not drawn */

    virtual ~PolylineParticle();
    virtual void step(const Emitter *element, f32 seconds);
    virtual void draw(const ParticleView *view, f32 time);
};

/* sizeof is 0x180. */

struct RunningPolylineEmitter : RunningEmitter {
    RunningPolylineEmitter(RunningEffect *effect, Emitter *emitter, s32 mostParticles);
    virtual ~RunningPolylineEmitter();
    virtual Particle *makeParticle(ParticleBirth *birth);

    static void *operator new(__SIZE_TYPE__, void *place) { return place; }
    static void operator delete(void *memory) { effectHeap_release(memory); }
};

extern "C" {
void PolylineEmitter_construct(PolylineEmitter *self, const simd::Octaword *name);
PolylineSettings *PolylineSettings_assign(PolylineSettings *self, const PolylineSettings *from);
/* Enters the present place of the particle and draws the line. time: its age as a part of its life, 0 to 1. */
void PolylineParticle_drawLine(PolylineParticle *self, const ParticleView &view, bool directional, f32 time);
}

#endif
