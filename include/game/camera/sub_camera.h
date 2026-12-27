#ifndef GAME_CAMERA_SUB_CAMERA_H
#define GAME_CAMERA_SUB_CAMERA_H

#include "game/types.h"

struct CameraControl;

/*
 * One of the cameras of the stage: from where it looks, and to where. All cameras are in the list D_00647A78, but only one is in use at a
 * time (cameras_getCurrent); cameras_change changes to another one. The class belongs to the original file entity (area objects);
 * here is what SubCamera needs.
 */
struct Camera {
    simd::Octaword name;    /* 0x10 */
    simd::Vector eye;       /* 0x30: a position in the stage */
    simd::Vector target;    /* 0x40: the point it looks at */
    simd::Vector up;        /* 0x50: with the sign turned round: 0, -1, 0 for a picture that is upright */
    simd::Vector eyeOffset, targetOffset;   /* 0x60: added to eye and target */
    f32 roll;               /* 0x80: turns the picture around the direction of view, in radians */
    f32 fieldOfView;        /* 0x84: degrees, 60 at first */
    f32 advance;            /* 0x88: how far the picture is taken in front of the eye */
    void *subject;          /* 0x8C */
    void *unknown_90;       /* a list that the camera owns */

    Camera(const simd::Octaword &name);
    virtual ~Camera();
    virtual void onUse(Camera *last);   /* 0x08: it is the one in use from now on */
    virtual void onLeave();             /* 0x0C: another one is in use from now on */
    virtual void beforeView();          /* 0x10: every frame, before the view is set for drawing */
    virtual void step();                /* 0x14: every frame, moves it */
    virtual CameraControl *getControl(u128 name);   /* 0x18: 0 if it has none */
};

/* sizeof is 0xA0. */

/*
 * The camera of a SubCameraEntity, whose picture is shown on a texture. It stays at the place of the entity, which writes the target
 * again before each picture: the object it follows, or a fixed point 50 in front of the camera.
 *
 * If it is the camera in use, which is possible with the debug functions of the cameras, the second controller flies it around.
 */
struct SubCamera : Camera {
    SubCamera(const simd::Octaword &name) : Camera(name) {}
    virtual ~SubCamera();
    virtual void beforeView();
    virtual void step();
};

/* sizeof is 0xA0. */

extern "C" {
/* Makes the camera and adds it to the list of all cameras. */
SubCamera *SubCamera_create(const simd::Octaword &name);
void cameras_add(Camera *camera);     /* adds a camera to the list */
Camera *cameras_getCurrent();                /* the camera in use */
}

#endif
