#ifndef GAME_GAME_VIBRATION_H
#define GAME_GAME_VIBRATION_H

/*
 * The vibration of the controllers. The file "vibration" (folder "/startup", XML) holds waves with names:
 *
 *     <Wave name="..." time="...">
 *         <ActuatorLite>  <Key time="..." value="..."/> ... </ActuatorLite>
 *         <ActuatorHeavy> <Key time="..." value="..."/> ... </ActuatorHeavy>
 *     </Wave>
 *
 * A controller has two motors: the light one can only run or stand still, the heavy one has a strength. vibration_play starts
 * a wave by its name; several can run at the same time, the strongest one counts. The option "vibration_flag" of the player
 * switches all of it off.
 */

#include "game/types.h"

#ifdef __cplusplus
#include "game/xml_reader.h"

/* A value at a time. time goes from 0.0 to 1.0, the end of the wave (probably, from how the waves are read). */
struct VibrationKey {
    f32 time, value;

    VibrationKey(f32 time, f32 value) : time(time), value(value) {}
};

/* A vector of the C++ library. */
struct VibrationKeys {
    VibrationKey *first, *last, *end;       /* last: behind the last one; end: of the memory */
};

struct VibrationWave {
    simd::Octaword name;
    f32 time;                       /* 0x20: seconds */
    VibrationKeys light;            /* 0x24: ActuatorLite */
    VibrationKeys heavy;            /* 0x30: ActuatorHeavy */
};                                  /* 0x40 */

/* A wave that runs. */
struct Vibration {
    VibrationWave *wave;
    s32 controller;                 /* 0x04: 0 or 1 */
    f32 stretch;                    /* 0x08: factor for the time of the wave */
    f32 strength;                   /* 0x0C: factor for its values */
    f32 elapsed;                    /* 0x10: seconds */
};                                  /* 0x14 */

/* All waves that run, and fixed levels for a number of frames, which nobody uses. */
struct VibrationPlayer {
    Vibration **first, **last, **end;       /* a vector of the C++ library */
    f32 heldHeavy;                  /* 0x0C */
    f32 heldLight;                  /* 0x10 */
    s32 heldFrames;                 /* 0x14 */
};                                  /* 0x18 */

/* The waves of the file: a vector of the C++ library. */
struct VibrationWaves {
    VibrationWave **first, **last, **end;

    u32 size() const { return last - first; }
    VibrationWave *&operator[](u32 index) { return *(first + index); }
};

/* Reads the file. */
struct VibrationReader : XmlReader {
    VibrationWave *wave;            /* 0x08: the one that is read, or 0 */
    s32 motor;                      /* 0x0C: whose keys are read: READ_NOTHING, READ_LIGHT, READ_HEAVY */

    VibrationReader() { wave = 0; }
    virtual ~VibrationReader() {}
    virtual void startElement(const char *element, const char **attributes);
    virtual void endElement(const char *element);

    enum { READ_NOTHING, READ_LIGHT, READ_HEAVY };
};

extern "C" {
void vibration_load();              /* once, when the program starts */
void vibration_unload();            /* when it ends */

/* Starts the wave with this name; nothing happens if there is none. stretch and strength are factors, usually 1.0. */
void vibration_play(s32 controller, const simd::Octaword *name, f32 stretch, f32 strength);
void vibration_stopAll();

/* From the main loop, one after the other, in every frame. */
void vibration_advance(f32 seconds);
void vibration_apply();
}

#endif

#endif
