#ifndef GAME_GADGETS_CAMERA_H
#define GAME_GADGETS_CAMERA_H

/*
 * The cameras, as far as the gadgets know them: the radar and the view through the scope of the slingshot each have one of
 * their own. The classes belong to the area camera.
 */

#include "game/gadgets/gadget.h"
#include "m2c_ee_packed.h"
#include "mmi.h"

/* Something that a camera can follow: a monkey of the radar's table (transmitters_watch chooses it) or the player
 * (PlayerCameraTarget_get). The class belongs to the area game. */
struct WatchedTarget {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual u128 getPosition();     /* 0x08 */
    virtual u128 getDirection();    /* 0x0C: where it looks */
};

/* How a camera stands to what it looks at. The rates say how fast it goes there; their unit is not known
 * (0 to 30). */
struct CameraSettings {
    f32 lookHeight;                 /* height of the point it looks at, over the subject */
    f32 lookRate, lookRate2;
    f32 height;                     /* 0x0C */
    f32 heightRate, heightRate2;
    s32 flags;                      /* 0x18 */
    f32 distance, distanceRate;     /* 0x1C */
    f32 roll, rollRate;             /* 0x24 */
    f32 yaw;                        /* 0x2C: the side from which it looks, radians */
    u8 unknown_30[0x38];
};                                  /* 0x68 */

/* The calculation of a camera that follows somebody. */
struct FollowCamera {
    u8 unknown_000[0x60];
    PointTween unknown_060;         /* 0x060: two distances that are added while the camera moves, probably */
    u8 unknown_0C0[0x60];
    PointTween unknown_120;         /* 0x120 */
    AngleTween yaw;                 /* 0x180 */
    u8 unknown_19C[0x68];
    CameraSettings settings;        /* 0x204 */
    CameraSettings normalSettings;  /* 0x26C: settings comes back to them, probably */
};

/* Bits of CameraSettings::flags. */
enum CameraFlag {
    CAMERA_FLAG_40 = 0x40,          /* unknown; the cameras of the net and the flyer clear it */
    CAMERA_FLAG_80 = 0x80,          /* unknown; the camera of the change of costumes clears it */
    CAMERA_STICK_ZOOMS = 0x200      /* the right stick, up and down, changes the field of view: 20 to 60 degrees (0x0031D05C) */
};

enum CameraMode {
    CAMERA_FOLLOWS = 0,
    CAMERA_RESTS = 2                /* another camera is in use, or there is nothing to follow */
};

/* The part of a camera that moves it. */
struct CameraControl {
    virtual FollowCamera *getCamera();
    virtual void virtual_04(f32);
    virtual void virtual_08(f32);
    virtual void turnTo(s32, u128 direction, f32);  /* 0x0C: direction 0: behind the player, probably */
    virtual void virtual_10();
    virtual void virtual_14(s32);
    virtual void virtual_18();
    virtual void virtual_1C(s32);

    s32 mode;                       /* 0x04: CameraMode */
};

/* One of the cameras of the stage. The class belongs to the area camera. */
struct Camera {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual void virtual_10();
    virtual void virtual_14();
    virtual CameraControl *getControl(u128 name); /* 0x18 */

    simd::Octaword name;            /* 0x10 */
    u128 eye;                       /* 0x30 */
    u128 lookAt;                    /* 0x40 */
    u128 up;                        /* 0x50 */
    u128 eyeShake, lookAtShake;     /* 0x60: are added to eye and lookAt when the stage shakes */
    u8 unknown_80[4];
    f32 fieldOfView;                /* 0x84: probably */
    u8 unknown_88[4];
    WatchedTarget *subject;         /* 0x8C: what it follows; 0: nothing */

    inline bool isNamed(const simd::Octaword &other) const;
    bool isNotNamed(const simd::Octaword &other) const { return !isNamed(other); }
};

struct SceneLayer {
    u8 unknown_00[0x58];
    u64 views;                      /* the views that are drawn now, as ModelObject::views, probably */
};
struct SceneLayerList;
struct SelfCameraHelp;

extern "C" {
/* Cameras */
Camera *cameras_getCurrent();                                /* the one that is in use */
Camera *cameras_change(Camera *, s32, f32 seconds);      /* changes to another one; 0: at once */
void cameras_changeByName(const simd::Octaword *name, s32, f32 seconds);
s32 nullCameraTarget_get();                                    /* an object that new cameras need */
Camera *radarCamera_create(Player *owner, s32);              /* makes the camera of the radar */
void cameras_add(Camera *);                           /* adds a new camera to the list of all */
s32 cameras_remove(Camera *);                            /* deletes a camera */
CameraControl *playerCamera_findInterface();                         /* of the player's normal camera, "player_camera" */

SelfCameraHelp *FirstPersonHelp_get(u8 remove);
void FirstPersonHelp_show(SelfCameraHelp *, s32 state);        /* 1: the buzzer: L2 does nothing now */
Camera *scopeCamera_find();                                /* of the view through the scope, "player_scopecam"; 0 without one */

SceneLayerList *getSceneManager();
SceneLayer *SceneManager_getFirst(SceneLayerList *);            /* the first one */

/* The signs on the screen that belong to the gadget in the hand. The functions that get this object do not look at it. */
void *statusValues_get();
}

/* Are the two halves of a name the same? All 128 bits are compared. */
static inline s32 sameHalf(u128 a, u128 b)
{
    u64 equal = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: test the 64 bits for all ones in one register. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

static inline bool sameName(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameHalf(a.lo, b.lo) && sameHalf(a.hi, b.hi);
}

inline bool Camera::isNamed(const simd::Octaword &other) const
{
    return sameHalf(other.lo, name.lo) && sameHalf(other.hi, name.hi);
}

static inline bool otherName(const simd::Octaword &a, const simd::Octaword &b)
{
    bool equal = sameName(a, b);
    return !equal;
}

#endif
