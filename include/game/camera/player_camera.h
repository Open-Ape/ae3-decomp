#ifndef GAME_CAMERA_PLAYER_CAMERA_H
#define GAME_CAMERA_PLAYER_CAMERA_H

/*
 * The camera of the mini game "Mesal Gear Solid" (MGS). The stage has one MGSCamera, which the player of the mini game
 * creates. It does not calculate where it stands: it has a list of named views, and it goes to the first one that is active:
 *
 *     priority  name                who moves it, and when it is active
 *     0x2F      PreViewCamera       for one frame before and after the view from the player's eyes: the camera jumps to it and
 *                                   glides from there to the next view
 *     0x30      ViewCamera          the view from the player's eyes, while L1 or L2 is held
 *     0x34      PreIntrudeCamera    behind the player when he begins to crawl into a hole, for some frames (as PreViewCamera)
 *     0x38      IntrudeCamera       from his eyes while he is in the hole
 *     0x40      BehindCamera        from the side of a wall, while he stands with his back at it or hangs from its edge
 *     0x41      LuaCamera           while the player is in one of the boxes of the stage that bring their own view (zones)
 *     0x7F      BossCamera          the fights against a boss (area mgs)
 *     0x80      NormalCamera        always active: from above, looking north
 *
 * The player finds and starts the views by their names (mgsCamera_...). All those functions do nothing without a camera.
 */

#include "game/camera/camera.h"
#include "game/collision/stage_walls.h"

#pragma interface   /* the table of virtual functions is in the data of the game */

/* A place to look from. */
struct MGSCameraPose {
    simd::Octaword name;        /* 0x00: not set in the pose of the camera itself */
    simd::Vector eye;           /* 0x20 */
    simd::Vector lookAt;        /* 0x30 */
    simd::Vector up;            /* 0x40: (0, -1, 0) */
    simd::Vector angles;        /* 0x50: ViewCamera: how far the player looks to the side (x) and up (z), in degrees */
    simd::Vector startPosition; /* 0x60: ViewCamera: where the head was when the view began; not read */
};                              /* 0x70 */

/* One of the views, a node of the list MGSCamera::views. */
struct MGSCameraView : MGSCameraPose {
    u16 priority;               /* 0x70: the active view with the lowest number is used */
    u16 active;                 /* 0x72: bit 0 */
    MGSCameraView *next;        /* 0x74 */
    s32 framesLeft;             /* 0x78: PreIntrudeCamera: ends when they are over */

    bool isActive() const
    {
        u16 flags = active;
        return flags & 1;
    }
    u8 isIdle() const { return !(*(const u8 *)&active & 1); }   /* matching device: reads one byte */
};                              /* 0x80 */

/* How the camera goes from one view to the next: which part of the way it goes in each frame. */
enum MGSCameraChange {
    MGS_CAMERA_CUT = 0,         /* at once */
    MGS_CAMERA_FAST = 1,        /* a fifth, until it is there; then it sticks to the view */
    MGS_CAMERA_FOLLOW = 2,      /* a fifth, and it goes on so: the camera always lags a little behind */
    MGS_CAMERA_SLOW = 3         /* 0.08, until it is there */
};

/* The six points of a zone. The eye and lookAt each go along a line of their own while the player goes along the path. */
struct MGSCameraPath {
    simd::Vector start, end;            /* the path of the player */
    simd::Vector lookAtStart, lookAtEnd;
    simd::Vector eyeStart, eyeEnd;
};

enum MGSCameraZoneFlag {
    MGS_ZONE_ACTIVE = 1         /* the player is in it */
};

/* A box of the stage with a view of its own, a node of the list MGSCamera::zones. A stage describes it with an object
 * whose name begins with "mgs" and contains "cam". */
struct MGSCameraZone {
    simd::Octaword name;
    simd::Vector center;        /* 0x20 */
    simd::Vector halfSize;      /* 0x30 */
    MGSCameraPath path;         /* 0x40 */
    u8 unknown_A0[0x10];
    s32 kind;                   /* 0xB0: always 0; the view of another kind is not calculated */
    u32 flags;                  /* 0xB4: MGSCameraZoneFlag */
    MGSCameraZone *next;        /* 0xB8 */
    s32 priority;               /* 0xBC: the list is sorted by it; of several zones the last one counts */
};                              /* 0xC0 */

struct MGSCamera : Camera {
    MGSCameraPose pose;         /* 0x0A0: where it is now; eye, lookAt and up of the class Camera are copies */
    u8 unknown_110[0x10];
    simd::Vector shakeCenter;   /* 0x120: where the explosion was */
    u32 zoneActive;             /* 0x130: bit 0: the player is in a zone */
    s32 change;                 /* 0x134: MGSCameraChange */
    s32 changeUnused;           /* 0x138: set to 0 with change; nobody reads it */
    f32 shake;                  /* 0x13C: how much the picture shakes: 5 after an explosion, then 0.88 times as much each frame */
    MGSCameraView *views;       /* 0x140: sorted by priority */
    MGSCameraZone *zones;       /* 0x144 */
    MGSCameraView *zoneView;    /* 0x148: "LuaCamera", which all zones share; 0 until the first zone is made */
    void *ignoredObject;        /* 0x14C: the camera looks through its walls; a fight against a boss sets it to the boss */

    virtual ~MGSCamera();
    virtual void preDraw();
    virtual void update();
};                              /* 0x150 */

/* ---- The player, as far as his camera needs him. ---- */

/* Bits of MGSPlayerView::flags. */
enum MGSPlayerFlag {
    MGS_PLAYER_AT_WALL = 0x1,           /* stands with his back at a wall, or hangs: BehindCamera is active */
    MGS_PLAYER_PEEKS = 0x2,             /* leans out from the wall to look around its corner */
    MGS_PLAYER_IN_BOX = 0x2000,         /* sits under the cardboard box, probably; his model is another one then */
    MGS_PLAYER_HANGS = 0x4000,          /* hangs from an edge by his hands */
    MGS_PLAYER_CROUCHES = 0x400000,
    MGS_PLAYER_LOOKS = 0x800000,        /* the view from his eyes */
    MGS_PLAYER_IN_HOLE = 0x1000000,     /* crawls through a hole */
    MGS_PLAYER_CRAWLS_BACK = 0x4000000  /* feet first */
};

/*
 * The body of the player: MGSPlayerBody (game/entity/MGSPlayerEntity.h) with names for the fields that the camera reads. The
 * numbers behind 0x750 are lower in the Japanese version.
 */
struct MGSPlayerView {
    u8 pad000[0x210];
    simd::Vector position;      /* 0x210 */
    simd::Vector direction;     /* 0x220 */
    u8 pad230[0x340 - 0x230];
    simd::Vector wallNormal;    /* 0x340: of the wall he stands at */
    simd::Vector cameraNormal;  /* 0x350: the same, from the moment when he came to the wall */
    simd::Vector wallPosition;  /* 0x360: where he stands at it */
    u8 pad370[0x690 - 0x370];
    simd::Vector stick;         /* 0x690: direction of the left stick; x to the side, z up and down */
    u8 pad6A0[0x6B0 - 0x6A0];
    simd::Vector rightStick;    /* 0x6B0 */
    u8 pad6C0[0x6D4 - 0x6C0];
    f32 stickLength;            /* 0x6D4: how far it is pushed, 0 to 1 */
    f32 rightStickLength;       /* 0x6D8 */
    u8 pad6DC[0x6EE - 0x6DC];
    s16 cameraDelay;            /* 0x6EE: for so many frames ViewCamera does not follow the stick */
    u8 pad6F0[4];
    u32 flags;                  /* 0x6F4: MGSPlayerFlag */
    u8 pad6F8[0x73C - 0x6F8];
    f32 peeking;                /* 0x73C: how far he leans out, -1 to 1 for the two sides */
#ifdef VERSION_SCPS_15096
    u8 pad740[0x758 - 0x740];
#else
    u8 pad740[0x760 - 0x740];
#endif
    void *boxModel;             /* 0x760: the model for MGS_PLAYER_IN_BOX */
    u8 pad764[0x10];
    void *ignoredObject;        /* 0x774: the camera looks through its walls */
};

extern "C" {
extern MGSCamera *mgsCamera;                /* the camera of the stage, 0 without one */

/* ---- Views by name ---- */

MGSCamera *MGSCamera_create(const simd::Octaword *name);
/* Adds a view that is not active. -1 if that fails, else 0. */
s32 mgsCamera_addView(const simd::Octaword *name, const simd::Vector &eye, const simd::Vector &lookAt, const simd::Vector &up,
                      u16 priority);
void mgsCamera_removeView(const simd::Octaword *name);
MGSCameraView *mgsCamera_findView(const simd::Octaword *name);          /* 0 if there is none */
void mgsCamera_startView(const simd::Octaword *name, s32 change);       /* makes it active */
void mgsCamera_endView(const simd::Octaword *name, s32 change);         /* no effect if it is not active */
u128 mgsCamera_getEye(const simd::Octaword *name);
u128 mgsCamera_getLookAt(const simd::Octaword *name);
void mgsCamera_setEye(const simd::Octaword *name, u128 eye);
void mgsCamera_setLookAt(const simd::Octaword *name, u128 lookAt);

MGSCameraPose *mgsCamera_getPose();
void mgsCamera_setPose(u128 eye, u128 lookAt, u128 up);
void mgsCamera_shake(u128 center);                                      /* something exploded there */
void mgsCamera_ignoreObject(void *object);

/* ---- Zones ---- */

/* Every frame: which zone is the player in? */
void mgsCamera_updateZones(const simd::Vector *position);
MGSCameraZone *mgsCamera_addZone(const simd::Octaword *name, s32 kind, s32 priority, simd::Vector corner,
                                 simd::Vector otherCorner);
void mgsCamera_addZoneWithPoints(const simd::Octaword *name, s32 number, simd::Vector corner, simd::Vector otherCorner,
                                 simd::Vector start, simd::Vector end, simd::Vector lookAtStart, simd::Vector lookAtEnd,
                                 simd::Vector eyeStart, simd::Vector eyeEnd);
MGSCameraZone *mgsCamera_addZoneWithPath(const simd::Octaword *name, s32 number, u128 corner, u128 otherCorner,
                                         const MGSCameraPath *path);

/* ---- The views of the player; name says which one is moved ---- */

void mgsPlayer_updateNormalCamera(MGSPlayerView *self, const simd::Octaword *name);
void mgsPlayer_resetViewCamera(MGSPlayerView *self, const simd::Octaword *name);
void mgsPlayer_updatePreViewCamera(MGSPlayerView *self, const simd::Octaword *name);
void mgsPlayer_updateViewCamera(MGSPlayerView *self, const simd::Octaword *name);
void mgsPlayer_placePreIntrudeCamera(MGSPlayerView *self, const simd::Octaword *name);
void mgsPlayer_updatePreIntrudeCamera(MGSPlayerView *self, const simd::Octaword *name);
void mgsPlayer_updateIntrudeCamera(MGSPlayerView *self, const simd::Octaword *name);
void mgsPlayer_clearCamera(MGSPlayerView *self, const simd::Octaword *name);
void mgsPlayer_updateBehindCamera(MGSPlayerView *self, const simd::Octaword *name);

/* ---- The class itself ---- */

void MGSCamera_construct(MGSCamera *self, const simd::Octaword *name);
s32 MGSCamera_addView(MGSCamera *self, const simd::Octaword *name, const simd::Vector &eye, const simd::Vector &lookAt,
                      const simd::Vector &up, u16 priority);
MGSCameraZone *MGSCamera_addZone(MGSCamera *self, const simd::Octaword *name, s32 kind, s32 priority,
                                 const simd::Vector *corner, const simd::Vector *otherCorner);
void MGSCamera_removeView(MGSCamera *self, const simd::Octaword *name);
MGSCameraView *MGSCamera_findView(MGSCamera *self, const simd::Octaword *name);
void MGSCamera_endView(MGSCamera *self, const simd::Octaword *name, s32 change);
void MGSCamera_updateZones(MGSCamera *self, u128 position);
void MGSCamera_followView(MGSCamera *self);
void MGSCamera_keepOutOfWalls(MGSCamera *self);
void MGSCameraPose_construct(MGSCameraPose *self);
void MGSCameraView_construct(MGSCameraView *self, const simd::Octaword *name, const simd::Vector &eye,
                             const simd::Vector &lookAt, const simd::Vector &up, u16 priority);
void MGSCameraZone_construct(MGSCameraZone *self, const simd::Octaword *name, s32 kind, s32 priority, u128 corner,
                             u128 otherCorner);
bool MGSCameraZone_contains(MGSCameraZone *self, u128 position);
}

#endif
