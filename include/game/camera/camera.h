#ifndef GAME_CAMERA_CAMERA_H
#define GAME_CAMERA_CAMERA_H

/*
 * The base class of all cameras and the functions of the list of cameras (they lie in the file of Entity, 0x0020B498 to
 * 0x0020C19C). A stage has many cameras at once, each with a name; one of them is in use. Every frame runs all of them:
 *
 *   update    (cameras_step, with the update of all objects) each camera calculates its eye, lookAt, up and roll. Then the
 *             camera in use gives the view; for some seconds after a change it is mixed with the view of before.
 *   preDraw   (cameras_update, with the preDraw of all objects) afterwards the view goes to the renderer.
 */

#include "game/types.h"

struct CameraControl;

struct Camera {
    simd::Octaword name;        /* 0x10 */
    simd::Vector eye;           /* 0x30: where it stands */
    simd::Vector lookAt;        /* 0x40: the point in the middle of the picture */
    simd::Vector up;            /* 0x50: which way is up in the picture; (0, -1, 0) for an upright one */
    simd::Vector eyeShake;      /* 0x60: is added to eye */
    simd::Vector lookAtShake;   /* 0x70: is added to lookAt */
    f32 roll;                   /* 0x80: turns the picture, radians */
    f32 fieldOfView;            /* 0x84: degrees; 60 at first */
    f32 forward;                /* 0x88: the eye is moved so far towards lookAt; 0 at first */
    void *subject;              /* 0x8C: what it follows; 0: nothing */
    void **requests;            /* 0x90: list of the CameraRequests (game/player/states.h) that want to change its settings */

    /* 0x00, 0x04: the destructor, and the one that also frees the camera */
    virtual ~Camera();
    virtual void onSelect(Camera *previous);    /* 0x08: it is in use from now on */
    virtual void onDeselect();                  /* 0x0C: another one is in use from now on */
    virtual void preDraw();                     /* 0x10 */
    virtual void update();                      /* 0x14 */
    virtual CameraControl *getControl(u128 name); /* 0x18: a part of the camera, or 0 */
};

/* A class below it begins with its own members at 0x94. */

extern "C" {
void Camera_construct_base(Camera *self, const simd::Octaword &name);   /* the constructor of Camera */
void Camera_destruct_base(Camera *self);                               /* its destructor */

s32 cameras_getCount();                                /* how many cameras there are */
Camera *cameras_get(s32 index);                   /* the camera with this number, or 0 */
Camera *cameras_find(const simd::Octaword *name);  /* the one with this name, or 0 */
s32 cameras_getIndex(const simd::Octaword *name);      /* its number, or -1 */
Camera *cameras_getCurrent();                            /* the one in use */
/* Changes to the camera with this name. The view goes there in so many seconds; 0: at once. */
void cameras_changeByName(const simd::Octaword *name, s32 unused, f32 seconds);
u128 cameras_getEye();                               /* the eye of the view that is drawn now, */
u128 cameras_getTarget();                               /* and the point it looks at */
}

#endif
