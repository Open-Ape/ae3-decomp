#ifndef GAME_GADGETS_RADAR_H
#define GAME_GADGETS_RADAR_H

/*
 * The Monkey Radar: a lamp in the player's hand (Radar) that is pointed with the right stick and turns red when something is
 * in its direction. The radar has a camera of its own: it flies to the monkey that was found, a small picture on the screen
 * shows what it sees (RadarScreen), and with L2 the player looks through it (MonkeyCamera).
 * docs/game/gadgets/radar.md tells the whole story.
 *
 * "MonkeyCamera" is the original name of the state, all others are ours.
 */

#include "game/gadgets/camera.h"

struct RadarTarget {
    simd::Octaword name;            /* of the monkey or the area, or the text "drop_..._position" */
    u128 axes[3];                   /* 0x20: with position a matrix */
    u128 position;                  /* 0x50 */
    s32 kind;                       /* 0x60: TargetKind */
    u8 unknown_64[0x0C];
};                                  /* 0x70 */

struct SceneCamera;

/* Where a view of the scene is drawn to. */
struct ViewPicture {
    s32 width, height;
    void *texture;
};

/* A second view of the scene that is drawn into a texture. Scene_addSubScreen adds one to the scene. The class belongs to the
 * area models. */
struct SceneView {
    virtual u8 isOn() = 0;                              /* 0x00: is it drawn in this frame? */
    virtual u128 getEye() = 0;                          /* 0x04 */
    virtual s32 setCamera(SceneCamera *camera) = 0;     /* 0x08 */
    virtual s32 getPicture(ViewPicture *picture) = 0;   /* 0x0C */
    virtual void virtual_10();
};

struct Radar;

/* The picture of the radar's camera, 128 x 128 pixels. */
struct RadarScreen : SceneView {
    Radar *radar;

    virtual u8 isOn();
    virtual u128 getEye();
    virtual s32 setCamera(SceneCamera *camera);
    virtual s32 getPicture(ViewPicture *picture);
};

enum RadarSignal {
    SIGNAL_OFF = 0,
    SIGNAL_SEARCHING = 1,           /* blue light */
    SIGNAL_FOUND = 2                /* red light */
};

/* What the small picture on the screen shows (RadarPicture_draw draws it). */
enum RadarPicture {
    PICTURE_HIDDEN_MONKEY = 0,      /* a faint monkey sign behind noise */
    PICTURE_AREA = 1,               /* looks the same */
    PICTURE_LIVE = 2,               /* what the camera sees; it is drawn in every frame. The first four frames are noise */
    PICTURE_STILL = 3,              /* what the camera saw in the first two frames, with half as much noise */
    PICTURE_NONE = 4                /* only noise */
};

/* The name of what was found: empty at first. */
struct FoundName : simd::Octaword {
    FoundName()
    {
        lo = 0;
        hi = 0;
    }
};

/* The radar in the player's hand. */
struct Radar : Gadget {
    s32 signal;                     /* 0x080: RadarSignal */
    EffectHandle light;             /* 0x084 */
    f32 strength;                   /* 0x088: 0 to 1: rises while there is a target, falls without one */
    f32 soundSpeed;                 /* 0x08C: the nearer the target, the faster: 1.0 to 1.4 */
    f32 distance;                   /* 0x090: from the lamp to the target */
    u128 targetPosition;            /* 0x0A0: where the last monkey was when it was found */
    FoundName monkey;               /* 0x0B0: name of the monkey that was found; 0: none */
    u128 direction;                 /* 0x0D0: where the player points the radar */
    Vector lampPosition;            /* 0x0E0: in the world */
    Vector lampDirection;           /* 0x0F0 */
    Matrix *head;                   /* 0x100: matrix of the joint that turns to the target, relative to the model */
    Heading aim;                    /* 0x110: where the lamp turns to, in the world */
    Camera *camera;                 /* 0x1D0 */
    bool drawsPicture;              /* 0x1D4: the picture of the camera is drawn in this frame */
    s32 pictureFrames;              /* 0x1D8: for so many frames it has been drawn; counts to 2 */
    s32 unknown_1DC;
    RadarScreen screen;             /* 0x1E0 */
    s32 textureNumber;              /* 0x1E8 */
    s32 unknown_1EC;
    void *texture;                  /* 0x1F0: the picture is drawn into it */

    inline Radar(PlayerBody *owner);
    inline virtual ~Radar();
    virtual void onSelect();
    virtual void onDeselect();
    virtual void attach();
    virtual void onUpdate();

    void search();
    void updateSignal(bool works, bool found);
    inline bool hasMonkey() const;
    inline void forgetMonkey();
};                                  /* 0x200 */

/* The state in which the player looks through the camera of the radar and stands still. L2, R1 or R2 ends it, and so
 * does the loss of the monkey. */
struct MonkeyCamera : PlayerState {
    PlayerState *(MonkeyCamera::*phase)();              /* 0x2C */
    f32 time;                       /* 0x34: seconds */
    simd::Octaword lastCamera;      /* 0x40: name of the camera to which the picture goes back */
    bool wasLying;                  /* 0x60 */
    u8 isFalling;                   /* 0x61: the player was in the air at the start and has not come down yet */

    inline MonkeyCamera(u128 name, PlayerBody *player);
    inline virtual ~MonkeyCamera();
    inline virtual PlayerState *update();

    inline PlayerState *begin();
    inline PlayerState *look();
};                                  /* 0x70 */

struct TextureTable;

extern "C" {
/* The radar, or 0. */
extern Radar *theRadar;
/* Seconds until L2 opens the view again. */
extern f32 radar_viewDelay;

f32 radar_findFreeSide(WatchedTarget *target);
Radar *Radar_create(PlayerBody *player);
PlayerState *radar_createAction(const PlayerState *state);
s32 radar_wantsView(PlayerBody *player);

/* The table of what the radar can find in the stage. It is filled anew in every frame. */
extern s32 transmitters_count;                                  /* number of entries */
RadarTarget *transmitters_get(s32 index);
RadarTarget *transmitters_find(const simd::Octaword *name); /* the entry with this name, or 0 */
void transmitters_watch(const simd::Octaword *name);         /* chooses the WatchedTarget */
WatchedTarget *transmitters_getWatched();

/* The small picture and the signal on the screen. */
void StatusValues_setRadarPicture(void *display, s32 picture);         /* RadarPicture */
/* Shows a signal for 0.12 seconds. mark: 1 a monkey, 2 anything else, 3 the lost club, 4 the lost net */
void StatusValues_setRadar(void *display, s32 mark, f32 strength, f32 unused);

f32 angleOfDirection(u128 direction);                      /* the angle of a direction along the ground */

void camera_playZoomUpSound();                                   /* sound "COM3_NSYS_Camera_ZoomUP" */
void camera_playZoomDownSound();                                   /* sound "COM3_NSYS_Camera_ZoomDown" */
/* Notes for the scripts of the stage that the view is open and which monkey it shows ("openMonkeyCamera"), and that it is
 * closed again ("closeMonkeyCamera"). */
void stageCommand_openMonkeyCamera(const simd::Octaword *monkey);
void stageCommand_closeMonkeyCamera();

/* Views of the scene */
void Scene_addSubScreen(SceneLayer *, SceneView *);          /* adds a view */
void Scene_removeSubScreen(SceneLayer *, SceneView *);          /* removes it */
void SceneCamera_setSize(SceneCamera *, s32 width, s32 height);
void SceneCamera_lookAt(SceneCamera *, u128 eye, u128 lookAt, u128 up, f32);
void SceneCamera_setAngle(SceneCamera *, f32 fieldOfView);
void SceneCamera_update(SceneCamera *);                      /* calculates its matrices */
TextureTable *getTexDb();
s32 TexDb_find(TextureTable *, const simd::Octaword *name);
void *TexDb_getPixels(TextureTable *, s32 number);

}

/* The rest of this file is the functions that the original had inside the classes. */

/* ---- Radar ---- */

/* matching device: functions, because the names lie among the numbers of the file and not beside the constructor. */
static inline const simd::Octaword &headName()
{
    static const Name32 HEAD = {"jnt_shaft1"};
    return HEAD.name;
}

static inline const simd::Octaword &pictureName()
{
    static const Name32 PICTURE = {"sarucam"};
    return PICTURE.name;
}

/* The radar comes with its camera and the texture for the picture. */
inline Radar::Radar(PlayerBody *owner)
    : Gadget(gadget_getModelName("rad"), owner, GADGET_RADAR), signal(SIGNAL_OFF), soundSpeed(0.0f), distance(0.0f),
      drawsPicture(false), pictureFrames(0), unknown_1DC(0)
{
    screen.radar = this;
    /* matching device: storing through a pointer keeps the store ahead of the copy of the name. */
    Radar **radar = &theRadar;
    *radar = this;
    Animator *animator = model->object->animator;
    /* matching device: 32 bytes of the stack frame stay unused. */
    Name32 reserve, name;
    name.name.lo = headName().lo;
    name.name.hi = headName().hi;
    s32 joint = Animator_findNode(animator, &name.name);
    head = Animator_getModelMtxArray(animator) + joint;
    Player *cameraOwner = player->player;
    camera = radarCamera_create(cameraOwner, nullCameraTarget_get());
    Scene_addSubScreen(SceneManager_getFirst(getSceneManager()), &screen);
    name.name = pictureName();
    textureNumber = TexDb_find(getTexDb(), &name.name);
    texture = TexDb_getPixels(getTexDb(), textureNumber);
}

inline bool Radar::hasMonkey() const
{
    FoundName none;
    bool isEmpty = sameHalf(monkey.lo, none.lo) && sameHalf(monkey.hi, none.hi);
    return !isEmpty;
}

inline void Radar::forgetMonkey()
{
    FoundName none;
    monkey.hi = none.hi;
    monkey.lo = none.lo;
}

inline Radar::~Radar()
{
    if (camera)
        cameras_remove(camera);
    Scene_removeSubScreen(SceneManager_getFirst(getSceneManager()), &screen);
    theRadar = 0;
}

/* ---- MonkeyCamera ---- */

inline MonkeyCamera::MonkeyCamera(u128 name, PlayerBody *player)
    : PlayerState(name, player), phase(&MonkeyCamera::begin), time(0.0f), wasLying(player->lying),
      isFalling(PlayerBody_isInAir(player))
{
}

/* Goes back to the camera from before. The radar has to find its monkey again, and L2 waits for 10 frames. */
inline MonkeyCamera::~MonkeyCamera()
{
    stageCommand_closeMonkeyCamera();
    if (theRadar)
        theRadar->monkey = FoundName();
    cameras_changeByName(&lastCamera, 0, 0.0f);
    camera_playZoomDownSound();
    playerCamera_findInterface()->mode = CAMERA_FOLLOWS;
    PlayerEffects_setLoopVolume(&body->effects, 0, 1.0f);
    radar_viewDelay = game_pictureTime * 10.0f;
}

inline PlayerState *MonkeyCamera::update()
{
    return (this->*phase)();
}

/* The picture changes to the camera of the radar at once, and the sound of the radar gets quiet. */
inline PlayerState *MonkeyCamera::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_KEEPS_GADGET | STATE_KEEPS_LANDING;
    player->action = ACTION_PERFORM;
    lastCamera = cameras_getCurrent()->name;
    stageCommand_openMonkeyCamera(&theRadar->monkey);
    playerCamera_findInterface()->mode = CAMERA_RESTS;
    Camera *camera = theRadar->camera;
    if (camera) {
        cameras_change(camera, 0, 0.0f);
        camera_playZoomUpSound();
    }
    PlayerEffects_setLoopVolume(&this->body->effects, 0, 0.35f);
    phase = &MonkeyCamera::look;
    radar_viewDelay = game_pictureTime * 30.0f;
    return PlayerState_updateAll(this);
}

/* Every frame: ends the view when the monkey is gone, when another camera has taken over, or (after 15 frames) with a
 * button. */
inline PlayerState *MonkeyCamera::look()
{
    PlayerBody *player = this->body;
    time += game_pictureTime;
    PlayerBody_slowDown(player, 0.0f);
    if (isFalling && !PlayerBody_isInAir(player)) {
        isFalling = false;
        PlayerBody_playLanding(player);
    }
    PlayerEffects_moveLoop(&player->effects, player->position(), 0);

    bool over = false;
    Camera *camera = theRadar->camera;
    if (!camera || !camera->subject) {
        over = true;
    } else {
        RadarTarget *target = transmitters_find(&theRadar->monkey);
        if (!target || target->kind != TARGET_MONKEY)
            over = true;
        simd::Octaword current = cameras_getCurrent()->name;
        if (camera->isNotNamed(current)) {
            lastCamera = current;
            over = true;
        }
        if (time > game_pictureTime * 15.0f && PlayerBody_hasInput(player, INPUT_LEAVE_VIEW)) {
            player->noJump = player->noScope = true;
            over = true;
        }
    }
    if (over) {
#ifndef VERSION_SCPS_15096
        if (wasLying)
            player->lying = true;
#endif
        return playerState_createResting(player, 6, wasLying);
    }
    return 0;
}

#endif
