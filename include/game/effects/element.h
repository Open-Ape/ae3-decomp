#ifndef GAME_EFFECTS_ELEMENT_H
#define GAME_EFFECTS_ELEMENT_H

/*
 * An element is one part of an effect: the settings of a source of particles. There are three kinds, all below Emitter
 * (emitter.h): SpriteEmitter, PolylineEmitter and CylinderEmitter. The element itself only knows when the part begins, how long
 * it lasts and whether it is switched off.
 *
 * An element is a description and is never changed after loading. For each effect that plays, start makes a RunningElement of
 * it as soon as its birth time has come.
 */

#include "game/effects/parameter.h"

struct RunningEffect;
struct RunningElement;
struct EffectWorldFrame;

extern "C" void effectHeap_release(void *memory);

/* The answers of the functions that read and load effects: 0 is good, this bit means a failure. */
enum { EFFECT_FAILED = 0x8000 };

/* The settings that all elements have. */
struct ElementSettings : ParameterSet {
    f32 birthTime;          /* 0x08: "BirthTime": seconds from the start of the effect until this part begins */
    f32 life;               /* 0x0C: "Life": how many seconds it makes particles; 0 to 999 fields, 60 fields if not given */
    EffectCurve::Switch mask;   /* 0x10: "Mask": the part is switched off and never starts */
    s32 unknown_14;         /* 0x14: not set and not used by the element */

    ElementSettings();
    virtual ~ElementSettings() {}
};

/* sizeof is 0x18. */

struct Element {
    simd::Octaword name;        /* 0x10 */
    ElementSettings settings;   /* 0x30 */
    const char *className;      /* 0x48: "SpriteEmitter", "PolylineEmitter" or "CylinderEmitter" */
    u32 hidden;                 /* 0x4C: bit 0: the part does not start; the game never sets it */

    Element(const simd::Octaword &name, const char *className);

    virtual ~Element();
    /* All settings have been read: frees what only the reading needs. */
    virtual void finish() { releaseParameters(); }
    /* Sets the value with this name from the text; EFFECT_FAILED if there is no such value. */
    virtual s32 read(const simd::Octaword *name, ParameterText *text);
    /* Gets what the element needs for drawing (its texture) after the whole file has been read. */
    virtual s32 load();
    virtual void releaseParameters();
    virtual Element *clone() = 0;
    /* Makes the part of a playing effect that this element describes; 0 if there is no memory. */
    virtual RunningElement *start(RunningEffect *effect) = 0;
};

/* sizeof is 0x50. */

/* What an element at work is doing (the answer of RunningElement::step). */
enum RunningElementState {
    ELEMENT_WORKING = 0,        /* makes particles */
    ELEMENT_FADING = 1,         /* its life is over, its last particles are still there */
    ELEMENT_ENDED = 2           /* nothing is left: it is deleted */
};

/* An element that is at work in a playing effect: makes particles, moves and draws them. */
struct RunningElement {
    Element *element;           /* 0x04 */
    RunningEffect *effect;      /* 0x08 */
    s32 unknown_0C;             /* 0x0C */
    f32 time;                   /* 0x10: seconds since it began */

    virtual ~RunningElement() {}
    /* Its memory comes from the heap for effects (emitter.cpp). */
    static void operator delete(void *memory) { effectHeap_release(memory); }
    /* Moves on by this time; the answer is a RunningElementState. */
    virtual s32 step(f32 seconds) { return 0; }
    virtual void draw(const EffectWorldFrame *effectFrame, f32 seconds) {}
};

extern "C" {
/* Moves the element on and counts its time, unless it has ended; the answer of step. */
s32 RunningElement_update(RunningElement *self, f32 seconds);
}

#endif
