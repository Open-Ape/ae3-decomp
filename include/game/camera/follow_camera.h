#ifndef GAME_CAMERA_FOLLOW_CAMERA_H
#define GAME_CAMERA_FOLLOW_CAMERA_H

/*
 * The cameras that follow the player ("player_camera"), a monkey of the radar, and the view through the scope of the slingshot
 * ("player_scopecam"), as far as the states of the player and the gadgets use them: they change the settings for a while.
 * The functions of these cameras (0x0031C628 to 0x00321974) have no readable source yet; the names here come from them and
 * from the columns of the table MainCameraParam.exdb, which CameraSettings_load reads into CameraSettings.
 *
 * The camera stands behind its subject and turns behind him again when he runs to another side. In every frame it starts from
 * its normal settings; then the request (CameraRequest, game/player/states.h) with the highest priority may change them.
 */

#include "game/camera/camera.h"
#include "game/player/mover.h"

/* What a camera follows: the player (PlayerCameraTarget_get) or a monkey of the radar's table (transmitters_watch chooses it). */
struct CameraSubject {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual u128 getPosition();     /* 0x08 */
    virtual u128 getDirection();    /* 0x0C: where it looks */
    virtual u128 getVelocity();     /* 0x10: units in one frame, probably */
};

/* Bits of CameraSettings::flags; all are set at first. */
enum CameraFlag {
    CAMERA_STOPS_AT_WALLS = 0x1,    /* the eye does not go through walls */
    CAMERA_AVOIDS_WALLS = 0x10,     /* turns away before a wall comes between it and the subject */
    CAMERA_LOOKS_DOWN = 0x40,       /* looks down when the subject stands at a cliff: lookDown... */
    CAMERA_TURNS_BEHIND = 0x80,     /* turns behind the subject by itself: turnTime... */
    CAMERA_KEEPS_DISTANCE = 0x100,  /* goes back to distance when no wall is in the way */
    CAMERA_STICK_ZOOMS = 0x200      /* the right stick, up and down, changes the field of view: 20 to 60 degrees */
};

/* How the camera stands to its subject. In quotes: the column of MainCameraParam.exdb; in brackets the value without it. */
struct CameraSettings {
    f32 lookHeight;                 /* 0x00: "dst_hi": height of the point it looks at, over the subject (16) */
    f32 unknown_04;                 /* 0x04: 0.15; nobody reads it, probably; the gadgets set it as lookTime */
    f32 lookTime;                   /* 0x08: seconds in which the height of that point follows (1) */
    f32 height;                     /* 0x0C: "eye_hi": height of the eye over the subject (27) */
    f32 unknown_10;                 /* 0x10: 0.3; as unknown_04 */
    f32 heightTime;                 /* 0x14: seconds in which the height of the eye follows the subject (0.2) */
    s32 flags;                      /* 0x18: CameraFlag */
    f32 distance;                   /* 0x1C: "distance" (55) */
    f32 distanceTime;               /* 0x20: seconds in which it goes to this distance (2) */
    f32 roll;                       /* 0x24: turns the picture, radians (0) */
    f32 rollTime;                   /* 0x28: seconds (0) */
    f32 yaw;                        /* 0x2C: the side from which it looks, 0 is from behind, radians (0) */
    f32 stopWait;                   /* 0x30: "orbit_stop_wait": seconds until it turns behind a subject that has
                                     * stopped (0.33); 0: never */
    f32 unknown_34;                 /* 0x34: 2 */
    f32 turnTimeFront;              /* 0x38: "orbit_spd_f": seconds of the turn while the subject runs away (10), */
    f32 turnTimeBack;               /* 0x3C: "orbit_spd_r": towards the camera (20), */
    f32 turnTimeSide;               /* 0x40: "orbit_spd_s": or to a side (1.8) */
    f32 frontAngle;                 /* 0x44: "orbit_ang_f": what counts as away, degrees to each side (15), */
    f32 backAngle;                  /* 0x48: "orbit_ang_r": and what as towards (15) */
    f32 sideShift;                  /* 0x4C: "widen_side": so far the point it looks at goes to the side to which he runs (20) */
    f32 lookDownWait;               /* 0x50: "lkdown_wait": looking down at a cliff: after so many seconds (0.33) */
    f32 lookDownFront;              /* 0x54: "lkdown_front": if the ground so far in front of the subject (10) */
    f32 lookDownDepth;              /* 0x58: "lkdown_hi": is deeper than this (20) */
    f32 lookDownAngle;              /* 0x5C: "lkdown_ang": degrees (60) */
    f32 lookDownDistance;           /* 0x60: "lkdown_dist" (40) */
    f32 lookDownTime;               /* 0x64: "lkdown_time": seconds until it is there (1) */
};                                  /* 0x68 */

/* The calculation of the camera; lies at 0xA0 of the whole camera. Each value goes to its new one in its own time. */
struct FollowCamera {
    PointTween eye;                 /* 0x000: without eyeOffset */
    PointTween eyeOffset;           /* 0x060: goes to (0, CameraSettings::height, 0) */
    PointTween lookAt;              /* 0x0C0: without lookAtOffset */
    PointTween lookAtOffset;        /* 0x120: goes to (0, CameraSettings::lookHeight, 0) */
    AngleTween yaw;                 /* 0x180: the direction in which it looks */
    AngleTween pitch;               /* 0x19C: how far it looks down */
    AngleTween roll;                /* 0x1B8 */
    Tween distance;                 /* 0x1D4 */
    Tween zoom;                     /* 0x1EC: is added to the field of view, degrees */
    CameraSettings settings;        /* 0x204: of this frame */
    CameraSettings normalSettings;  /* 0x26C: settings begins with a copy of them in every frame */
};

enum CameraMode {
    CAMERA_RUNS = 0,
    CAMERA_RUNS_IN_USE = 1,         /* rests while another camera is in use */
    CAMERA_RESTS = 2
};

/* The part of a camera that others use: Camera::getControl("player_camera"). */
struct CameraControl {
    virtual FollowCamera *getCamera();          /* 0x00 */
    /* 0x04: at once behind the subject, plus an angle to the side (radians) */
    virtual void setYaw(f32 fromBehind);
    virtual void setPitch(f32 angle);           /* 0x08: at once */
    /* 0x0C: turns in 0.45 seconds: behind the subject, or into a direction if it looks by more than an angle past it */
    virtual void turn(bool intoDirection, u128 direction, f32 angle);
    virtual bool isTurning();                   /* 0x10: whether such a turn still runs */
    /* 0x14: jumps to the subject; restore: with the settings that it had when it was made */
    virtual void reset(bool restore);
    virtual void startFromView();               /* 0x18: takes over the present view, so that a change is not seen */
    virtual void holdYaw(bool hold);            /* 0x1C: does not turn by itself until the subject has gone 15 units */

    s32 mode;                                   /* 0x04: CameraMode */
    Camera *camera;                             /* 0x08 */
};

extern "C" {
/* The settings of a row of MainCameraParam.exdb; what the row does not have comes from the player's camera. False without one. */
s32 CameraSettings_load(CameraSettings *out, const simd::Octaword *row);
CameraControl *playerCamera_findInterface();                 /* of the player's camera */
Camera *scopeCamera_find();                        /* the view through the scope, 0 without one */
Camera *radarCamera_find();                        /* the camera of the radar, 0 without one */
}

#endif
