#ifndef GAME_BOSSES_CAMERA_H
#define GAME_BOSSES_CAMERA_H

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_base.h"

/*
 * The base class of all cameras of the game (constructor Camera_construct_base, file objects/entity). cameras_add enters a camera
 * in the list of all cameras; scripts and bosses switch to it by its name (cameras_changeByName, boss_switchCamera). The picture is
 * taken from position to target.
 */
struct Camera {
    simd::Octaword name;    /* 0x10 */
    u128 position;          /* 0x30 */
    u128 target;            /* 0x40: the point it looks at */
    u128 up;                /* 0x50 */
    u128 positionOffset;    /* 0x60 */
    u128 targetOffset;      /* 0x70 */
    f32 roll;               /* 0x80 */
    f32 viewAngle;          /* 0x84: degrees */
    f32 advance;            /* 0x88: moves the camera towards the target */
    u32 unknown_8C;
    void *settings;         /* 0x90: list of objects that write to the camera (Camera_addRequest) */

    virtual ~Camera();                      /* 0x00, 0x04 */
    virtual void onEnter(Camera *before);   /* 0x08: it becomes the current camera */
    virtual void onLeave();                 /* 0x0C: another one becomes the current camera */
    virtual void update();                  /* 0x10: each frame, for all cameras */
    virtual void step();                    /* 0x14: each frame, before the view is computed */
    virtual s32 virtual_18();               /* 0x18: 0 */
};

/* sizeof is 0xA0, but a class below it begins with its own members at 0x94. */

/* Stands still. Both points come from the table boss_camera_tbl.exdb: rows <name>_cam and <name>_ref. */
struct boss_FixedCamera : Camera {
    virtual ~boss_FixedCamera() {}
    virtual void update();
};

/* Which coordinates of the player move a boss_BattleCamera. */
enum boss_BattleCameraRule {
    BATTLE_CAMERA_XYZ = 0,  /* each coordinate moves the same coordinate of the camera */
    BATTLE_CAMERA_X = 1,    /* the height of the camera follows x of the player */
    BATTLE_CAMERA_Z = 2,    /* the height of the camera follows z of the player */
    BATTLE_CAMERA_3 = 3     /* the same as 0 */
};

/*
 * The usual camera of a fight: it moves between two poses in step with the place of the player inside a box. All six points
 * come from boss_camera_tbl.exdb: <name>_camMin, _camMax, _refMin, _refMax, _posMin, _posMax. 0x110 bytes.
 */
struct boss_BattleCamera : Camera {
    u128 positionFrom, positionTo;  /* 0xA0 */
    u128 targetFrom, targetTo;      /* 0xC0 */
    u128 boxLow, boxHigh;           /* 0xE0 */
    boss_BattleCameraRule rule;     /* 0x100 */

    virtual ~boss_BattleCamera() {}
    virtual void update();
    virtual u128 getSubject();              /* 0x1C: the position of the player */
    virtual f32 virtual_20(f32 value);      /* 0x20: returns its argument; nothing calls it here */
};

/* The cameras "near" and "far" of the pink boss: a boss_BattleCamera with two more points that nothing here reads. 0x130 bytes. */
struct boss_PinkBattleCamera : boss_BattleCamera {
    u128 playerAtStart;     /* 0x110 */
    u128 unknown_120;       /* 0x120: 0 */
};

/* "triAttack" of the last boss: keeps a fixed distance to the player. 0xC0 bytes. */
struct boss_TripleAttackCamera : Camera {
    u128 fromPlayer;        /* 0xA0: from the player to the camera */
    u128 targetFromPlayer;  /* 0xB0 */

    virtual ~boss_TripleAttackCamera() {}
    virtual void update();
};

/* A curve through three points (Curve_setThreePoints makes it, Curve_calculatePoint samples it). */
struct Curve {
    u128 basis[10];
    s32 unknown_A0;
    f32 time;               /* 0xA4: 0 to 1 */
    s32 valid;              /* 0xA8: 0 after time has changed */
    s32 unknown_AC;
};

/* "Janet" of the yellow boss: x of the player moves camera and target along two curves, z moves both. 0x210 bytes. */
struct boss_JanetCamera : Camera {
    Curve positionCurve;    /* 0xA0 */
    Curve targetCurve;      /* 0x150 */
    f32 time;               /* 0x200 */

    virtual ~boss_JanetCamera() {}
    virtual void update();
};

/* "Janet3": the mixture of Janet2 and Janet, by x of the player from -200 to -100. 0xA0 bytes. */
struct boss_JanetMixCamera : Camera {
    virtual ~boss_JanetMixCamera();
    virtual void update();
};

/* "RedCamera": behind the player, turned slowly towards the red boss. 0xD0 bytes. */
struct boss_RedCamera : Camera {
    u128 focus;             /* 0xA0: follows a point near the boss */
    u128 unknown_B0;
    u128 direction;         /* 0xC0: where it looks, without height */

    virtual ~boss_RedCamera() {}
    virtual void update();
};

/* A second camera with the name RedCamera, for the same boss. It never moves. 0xC0 bytes. */
struct boss_RedStillCamera : Camera {
    u128 unknown_A0, unknown_B0; /* 0, 0, 1 */

    virtual ~boss_RedStillCamera() {}
    virtual void update();
};

/* "BattleCamera3" of the red boss: moves back with z of the player and can shake. 0xA0 bytes. */
struct boss_BattleCamera3 : Camera {
    f32 shake;              /* 0x94: how far, in units of length; fades to 0 within shakeTime */
    f32 shakeTime;          /* 0x98: seconds left */

    virtual ~boss_BattleCamera3() {}
    virtual void update();
};

/* "Duel" of the blue boss: 65 units behind the player and 20 above, follows three quarters of x, looks at z = 850. 0xA0 bytes. */
struct boss_DuelCamera : Camera {
    f32 unknown_94;         /* 0x94: 0; nothing reads it */

    virtual ~boss_DuelCamera() {}
    virtual void update();
};

/* The path of a motion: time runs with speed (boss_Motion_construct, boss_Motion_getMatrix). */
struct MotionPath {
    simd::Octaword motion;  /* 0x00 */
    s32 running;            /* 0x20 */
    f32 time;               /* 0x24 */
};

/* "LaneCamera1" and "LaneCamera2" of the Goliac fight: along the motion sp1_a_cam1_mot_o. 0xE0 bytes. */
struct boss_LaneCamera : Camera {
    MotionPath path;        /* 0xA0 */
    s32 node;               /* 0xD0: the node sp1_a_cam1 of the motion */
    f32 startX, endX;       /* 0xD4: x of the player at the beginning and at the end of the path */
    f32 seconds;            /* 0xDC: length of the path */

    virtual ~boss_LaneCamera() {}
    virtual void update();
};

/* "CtrlCam": the bosses move it with the functions below, at once or within a time. All fights but the one of
 * the white boss have one. 0xF0 bytes. */
struct boss_ControlCamera : Camera {
    u128 now[2];            /* 0xA0: position, target */
    u128 goal[2];           /* 0xC0 */
    f32 seconds[2];         /* 0xE0: until the goal is reached; 0 to stand still */

    virtual ~boss_ControlCamera() {}
    virtual void update();
};

/* The settings of the camera of the player during a fight; the texts are those of the debug menu "camera test". Its word for
 * "lengthwise" can also mean "vertical", so the two names with Forward are not certain. */
struct boss_FightCameraSettings {
    f32 distance;           /* 0x00: "camera distance" */
    f32 distanceFactor;     /* 0x04: "correction of the distance" */
    f32 targetHeight;       /* 0x08: "height of the point it looks at" */
    f32 targetForward;      /* 0x0C: "lengthwise correction" of that point */
    f32 targetSide;         /* 0x10: "sideways correction" of that point */
    f32 eyeHeight;          /* 0x14: "height of the start" */
    f32 eyeSide;            /* 0x18: "sideways correction" of the start, the place of the camera */
    f32 eyeForward;         /* 0x1C: "lengthwise correction" of the start */
};

extern "C" {
/* The cameras of each fight, called by the manager or the constructor of the boss. */
void boss_createCamerasWhite(void);
void boss_createCamerasBlue(void);
void boss_createCamerasYellow(void);
void boss_createCamerasPink(void);
void boss_createCamerasRed(void);
void boss_createCamerasGoliac(void);
void boss_createCamerasGoliac2(void);
void boss_createCamerasSpecter(void);
void boss_createCameraAntenna(void);

/* A row of boss_camera_tbl.exdb: name and suffix are joined. */
u128 boss_readCameraPoint(const char *name, const char *suffix) throw();

/* These move the control camera of the running fight. Units of length, seconds, degrees. */
void boss_ControlCamera_setEye(u128 position);
void boss_ControlCamera_setTarget(u128 target);
void boss_ControlCamera_setViewAngle(f32 degrees);
void boss_ControlCamera_moveEye(u128 position, f32 seconds);
void boss_ControlCamera_moveTarget(u128 target, f32 seconds);
void boss_ControlCamera_setDistance(f32 distance);
f32 boss_ControlCamera_getDistance(void);
u128 boss_ControlCamera_getEye(void);
u128 boss_ControlCamera_getTarget(void);
void boss_ControlCamera_draw(void);

/* The camera of the player during a fight. */
void boss_FightCamera_load(void);
void boss_FightCamera_apply(void);
boss_FightCameraSettings *boss_FightCamera_getSettings(void) throw();
}

#endif
