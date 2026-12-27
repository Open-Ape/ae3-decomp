#ifndef GAME_ENTITY_BOSS_UTIL_MOTIONCAMERA_H
#define GAME_ENTITY_BOSS_UTIL_MOTIONCAMERA_H

#include "game/entity.h"

/* A motion that plays: its name, whether it has ended and its time. */
struct boss_MotionCameraMotion {
    simd::Octaword name;
    bool done;
    f32 time;
};

/* Moves the camera along a list of motions, one after the other (boss::Util::MotionCamera). */
struct boss_Util_MotionCamera : Entity {
    u8 pad58[0x60 - 0x58];
    boss_MotionCameraMotion motion; /* 0x60 */
    simd::Vector world[4];  /* 0x90: the matrix that places the motions in the world (boss_Util_MotionCamera_setPlace) */
    void *handle;           /* 0xD0 */
    bool ended;             /* 0xD4: the last motion is over */
    bool advanced;          /* 0xD5: the next motion began in this frame */
    bool zoom;              /* 0xD6: the motion also gives the zoom of the camera (boss_Util_MotionCamera_setUsesZoom) */
    const char **motions;   /* 0xD8: the names */
    s32 count;              /* 0xDC */
    s32 index;              /* 0xE0 */

    boss_Util_MotionCamera(const char **motions, void *count, void *name);
    virtual ~boss_Util_MotionCamera() throw();
    virtual void update();
};

/* sizeof is 0xF0. */

#endif
