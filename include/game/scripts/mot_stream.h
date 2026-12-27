#ifndef GAME_SCRIPTS_MOT_STREAM_H
#define GAME_SCRIPTS_MOT_STREAM_H

/*
 * MotStream: everything that moves in a demo ("real time demo": a scene that is played with the models of the game).
 *
 * The file of a demo ("/demo/<name>.str", DemoStream) is a row of blocks. The one with the key "motstream" goes to the
 * MotStreamChunkHandler inside the MotStream: a list of records (mot_stream_records.h) that creates actors, cameras, lights,
 * effects and planes and gives them keys, one after the other, while the demo runs. In each field motStream_showTime puts
 * everything where it is at that time, and motStream_dropOldKeys frees the keys that are over.
 *
 * Record 0x8008 brings a Lua script. Its functions demo_init and demo_end are called at the begin and the end; what else it can
 * do is in demo_script.h.
 *
 * MotStream, Key, CamKey, CamSwitchKey, Float4Key and Node are the names of the game (texts of its allocator, for example
 * "[with T = MotStream::CamKey]"). All others are ours. All times are in seconds.
 */

#include "game/types.h"
#include "game/scripts/containers.h"
#include "game/scripts/demo_script.h"

struct MatrixRows {
    u128 x, y, z;                   /* the axes */
    u128 position;
};
struct Matrix : MatrixRows {
    Matrix();                       /* leaves the matrix as it is */
};

/* What the demos need of a model of the scene and of the object that moves its bones. */
struct Animator {
    u8 unknown_00[0xC4];
    s32 boneCount;                  /* 0x0C4 */
    u8 unknown_C8[0x140 - 0xC8];
    s32 unknown_140;                /* 0x140: not 0: Animator_updateSimulations has something to do */
};
struct SceneModel {
    simd::Octaword name;
    u8 unknown_20[0x10];
    bool visible;                   /* 0x30 */
    u8 unknown_31;
    bool unknown_32;                /* 0x32: switched off for the blue boss and the soldiers of "Mesal Gear" */
    u8 unknown_33[0x50 - 0x33];
    Matrix world;                   /* 0x50 */
    u8 unknown_90[0xFC - 0x90];
    Animator *animator;             /* 0xFC */
    u8 unknown_100[0x118 - 0x100];
    s32 unknown_118;                /* 0x118: 2 for all actors */
};

/* A running effect; both numbers are -1 without one. */
struct EffectSlot {
    s16 index, serial;
};

/* ---- Keys: a value and the time from which on it holds ---- */

/* MotStream::Key: place of a node. */
struct Pose {
    u128 position;
    u128 rotation;                  /* a quaternion */
    u128 scale;
};
struct PoseKey : Pose {
    f32 time;                       /* 0x30 */
    bool jumps;                     /* 0x34: the key before it holds until this one, nothing in between */

    PoseKey() : jumps(false) {}
};                                  /* 0x40 */

/* MotStream::CamKey: a camera. */
struct CamKey {
    f32 time;
    f32 fieldOfView;
    u128 eye;                       /* 0x10 */
    u128 direction;                 /* 0x20: of the view */
    u128 down;                      /* 0x30: the demo player takes the negative as up */
};                                  /* 0x40 */

/* MotStream::CamSwitchKey: a cut to another camera. */
struct CamSwitchKey {
    f32 time;
    s32 camera;
};

/* MotStream::Float4Key: four numbers of a light or of the fog. */
struct Float4Key {
    f32 time;
    u128 value;                     /* 0x10 */

    Float4Key() {}
    Float4Key(const Float4Key &other) : time(other.time), value(other.value) {}
};                                  /* 0x20 */

/* A number: visible or not, the state of an effect or a light, the number of a texture, a named value. */
struct IntKey {
    s32 value;
    f32 time;

    IntKey() {}
    IntKey(const IntKey &other) : value(other.value), time(other.time) {}
};

/* A color. */
struct ColorKey {
    u8 channel[4];                  /* red, green, blue, alpha: 0 to 255 */
    f32 time;
};

/* ---- Tracks: keys in the order of their times ---- */

typedef GameVector<PoseKey> PoseKeys;
typedef GameVector<CamKey> CamTrack;
typedef GameVector<CamSwitchKey> CamSwitchTrack;
typedef GameVector<Float4Key> Float4Track;
typedef TimeList<IntKey> IntTrack;
typedef TimeList<ColorKey> ColorTrack;

/* The game's name for it is Node: a joint of an actor, or the actor itself. */
struct PoseTrack {
    simd::Octaword name;
    PoseKeys keys;                  /* 0x20 */
};                                  /* 0x30 */

/* ---- What a demo consists of ---- */

/* The number of the node that is the actor itself. */
enum { NODE_ACTOR = 0xFFFF, NODE_NOT_FOUND = -1 };

/* A model that moves in a demo. The joints get their places from the nodes: the animator of the model asks ActorMotion. */
struct DemoActor {
    simd::Octaword name;
    simd::Octaword modelName;       /* 0x20 */
    SceneModel *model;              /* 0x40 */
    SceneModel *weapon;             /* 0x44: net or club in the right hand of the player, or 0 */
    SceneModel *hat;                /* 0x48: a model on the head (jnt_head), or 0; nothing sets it */
    f32 length;                     /* 0x4C: time of the last key */
    s32 number;                     /* 0x50: in the list of the MotStream */
    s32 motion;                     /* 0x54: number in the table of the motions */
    GameVector<PoseTrack> nodes;    /* 0x58 */
    u8 unknown_68[8];
    PoseTrack place;                /* 0x70: the actor itself */
    IntTrack visibility;            /* 0xA0 */
    bool hasLamp;                   /* 0xA4: a monkey: updateLamp is called */
    bool hasEnergyLine;             /* 0xA5: the player: updateEnergyLine is called */
    bool lampIsOn;                  /* 0xA6 */
    EffectSlot effect;              /* 0xA8: of the lamp or of the energy line */
    /* 0xAC: what else is to be done in each step; one of them is set at most */
    bool isPink, isBlue, isYellow, isRed, isSpecter, isPlayer, isNpc, isSoldier;
    f32 shadowHeight;               /* 0xB4: motStream_getShadowHeight */
};                                  /* 0xC0 */

/* An effect of the demo. */
struct EffectTrack {
    simd::Octaword name;
    simd::Octaword effectName;      /* 0x20 */
    s32 repeats;                    /* 0x40: not 0: it is started again when it has ended */
    PoseTrack place;                /* 0x50 */
    IntTrack states;                /* 0x80: EffectState */
    EffectSlot effect;              /* 0x84 */
    s32 state;                      /* 0x88 */
    bool started;                   /* 0x8C */
};                                  /* 0x90 */

enum EffectState {
    EFFECT_ON = 1,
    EFFECT_FINISH = 2               /* ends it with EffectHandle_stop(effect, 1); every other number with 3 */
};

/* Changes a texture of a model: eyes and mouths. The texture has the name of the key: "<texture>.<number>". */
struct FaceTrack {
    simd::Octaword name;
    simd::Octaword texture;         /* 0x20: of the textures that take turns, without the number */
    simd::Octaword replaced;        /* 0x40: the texture in the model */
    simd::Octaword material;        /* 0x60: it is replaced only here */
    IntTrack numbers;               /* 0x80 */
    s32 actor;                      /* 0x84: number of the actor, -1 while it is not known */
    s32 unknown_88;                 /* 0x88: becomes 1 when there is no such actor */
};                                  /* 0x90 */

enum LightKind {
    LIGHT_AMBIENT = 0,
    LIGHT_DIRECTIONAL = 1,
    LIGHT_POINT = 2,
    LIGHT_SPOT = 3
};

/* A light of the demo. The light of the scene is made in the first step. */
struct LightTrack {
    simd::Octaword name;            /* "demo_" and the name in the record */
    s32 kind;                       /* 0x20: LightKind */
    s32 mask;                       /* 0x24: for which models it shines */
    PoseTrack place;                /* 0x30: position and, with its z axis, the direction (a spot shines against it) */
    ColorTrack colors;              /* 0x60 */
    IntTrack states;                /* 0x64: 0: it is switched off */
    Float4Track parameters;         /* 0x68: intensity (point and spot: its square), outer angle, difference to the inner angle */
};                                  /* 0x80 */

/* The base of the named values. */
struct ValueTrack;
struct ValueTrackMethods {
    void (*destruct)(ValueTrack *self);                             /* 0x00 */
    void (*destroy)(ValueTrack *self);                              /* 0x04: the same with delete */
    void (*dropOldKeys)(ValueTrack *self, f32 time);                /* 0x08 */
    void (*append)(ValueTrack *self, const IntKey *key);            /* 0x0C */
    s32 (*getValue)(ValueTrack *self, s32 *value, f32 time);        /* 0x10: false without a key */
};
struct ValueTrack {
    const ValueTrackMethods *vtable;
    simd::Octaword name;            /* 0x10 */
};
/* A number with a name that changes in the course of the demo: "Frame_step", "pink_face_type", "gomen_uso". */
struct IntValueTrack : ValueTrack {
    IntTrack values;                /* 0x30 */
};                                  /* 0x40 */

/* What a plane does with the picture behind or in front of it. */
enum PlaneKind {
    PLANE_OTHER = 0,                /* overlay_drawPicture; every other name */
    PLANE_FAR_FOCUS = 1,            /* "doff...", "FarFocus": blurs what is far away */
    PLANE_NEAR_FOCUS = 2,           /* "dofn...", "NearFocus": blurs what is near */
    PLANE_COLOR_ADJUST = 3          /* "ColorAdjust": colors the picture */
};

/* A plane in front of the camera for blur and colors. */
struct PlaneTrack {
    simd::Octaword name;
    PoseTrack place;                /* 0x20 */
    ColorTrack colors;              /* 0x50: the alpha is the strength: 255 for nothing */
    IntTrack visibility;            /* 0x54 */
    s32 kind;                       /* 0x58: PlaneKind */
};                                  /* 0x60 */

/* The fog of the scene while the demo runs. The one from before comes back at the end. */
struct FogSettings {
    u128 color;
    f32 values[4];                  /* 0x10 */
};
struct FogTrack {
    ColorTrack colors;
    Float4Track parameters;         /* 0x04 */
    bool hadFog;                    /* 0x14 */
    FogSettings before;             /* 0x20 */
    struct Scene *scene;            /* 0x40 */
};                                  /* 0x50 */

/* One of the handlers of the stream (DemoHandler in demo_handler.h). The names of the class and of onVisit are original. */
struct MotStreamChunkHandler {
    const void *vtable;
    MotStreamChunkHandler *previous, *next;
    bool active;                    /* 0x0C */
};

struct MotStream {
    simd::Octaword name;                    /* of the demo: "s006a_c" */
    Vector<DemoActor *> actors;             /* 0x20 */
    MotStreamChunkHandler handler;          /* 0x2C */
    u8 isGallery;                           /* 0x3C: the demo is shown in the gallery */
    Vector<CamTrack *> cameras;             /* 0x40 */
    CamSwitchTrack cuts;                    /* 0x4C */
    s32 camera;                             /* 0x5C: number of the present one */
    f32 time;                               /* 0x60 */
    u8 *setup;                              /* 0x64: the records of the file that stays in memory */
    Vector<EffectTrack *> effects;          /* 0x68 */
    Vector<FaceTrack *> faces;              /* 0x74 */
    Vector<LightTrack *> lights;            /* 0x80 */
    Vector<ValueTrack *> values;            /* 0x8C */
    Vector<PlaneTrack *> planes;            /* 0x98 */
    FogTrack *fog;                          /* 0xA4 */
    DemoScript script;                      /* 0xA8 */
    s32 playerWeapon;                       /* 0xBC: PlayerWeapon */
    s32 frame;                              /* 0xC0: number of the field that is shown, 59.94 in a second */
    f32 blackInTime;                        /* 0xC4: 1.0 without a setting */
    f32 whiteOutTime;                       /* 0xC8: 0.8 */
    f32 bgmStartTime;                       /* 0xCC: -1: the demo does not start music */
};                                          /* 0xD0 */

/* The actor as a source of motion for the animator of its model. The base is in the area of the models. */
struct ActorMotion {
    const void *vtable;
    DemoActor *actor;
};

extern "C" {
extern MotStream *motStream;        /* the running demo, or 0 */

/* Tracks. The functions with a time answer false when the track has no key at all. */
void PoseKey_interpolate(Pose *out, const PoseKey *before, const PoseKey *after, f32 time);
void CamKey_interpolate(CamKey *out, const CamKey *before, const CamKey *after, f32 time);
void Float4Key_interpolate(Float4Key *out, const Float4Key *before, const Float4Key *after, f32 time);
void PoseTrack_dropOldKeys(PoseTrack *track, f32 time);
s32 PoseTrack_getPose(PoseTrack *track, Pose *out, bool *jumped, f32 time);
s32 PoseTrack_getMatrix(PoseTrack *track, Matrix *out, bool *jumped, f32 time);
void IntTrack_dropOldKeys(IntTrack *track, f32 time);
s32 IntTrack_append(IntTrack *track, const IntKey *key);
s32 IntTrack_getValue(IntTrack *track, s32 *value, f32 time);
void ColorTrack_dropOldKeys(ColorTrack *track, f32 time);
s32 ColorTrack_append(ColorTrack *track, const ColorKey *key);
s32 ColorTrack_getColor(ColorTrack *track, ColorKey *out, bool jumped, f32 time);
void Float4Track_dropOldKeys(Float4Track *track, f32 time);
s32 Float4Track_append(Float4Track *track, const Float4Key *key);
s32 Float4Track_getValue(Float4Track *track, Float4Key *out, f32 time);
void PoseKeys_append(PoseKeys *keys, const PoseKey *key);
s32 CamTrack_getKey(CamTrack *track, CamKey *out, f32 time);
void CamTrack_dropOldKeys(CamTrack *track, f32 time);
CamKey *CamTrack_erase(CamTrack *track, CamKey *place);
s32 CamSwitchTrack_getCamera(CamSwitchTrack *track, f32 time);

void DemoActor_construct(DemoActor *self, const simd::Octaword *name, const simd::Octaword *modelName,
                         const simd::Octaword *placeName, s32 number);
void DemoActor_createModel(DemoActor *self);
void DemoActor_destruct(DemoActor *self);
void DemoActor_update(DemoActor *self, f32 time);
void DemoActor_updateLamp(DemoActor *self);
void DemoActor_updateEnergyLine(DemoActor *self);
void DemoActor_updatePink(DemoActor *self, f32 time);
void DemoActor_updateBlue(DemoActor *self, f32 time);
void DemoActor_updateYellow(DemoActor *self, f32 time);
void DemoActor_updateRed(DemoActor *self, f32 time);
void DemoActor_updateSpecter(DemoActor *self, f32 time);
void DemoActor_drawPlayerShadow(DemoActor *self, f32 time);
void DemoActor_drawNpcShadow(DemoActor *self, f32 time);
void DemoActor_drawSoldierShadow(DemoActor *self, f32 time);
void DemoActor_dropOldKeys(DemoActor *self, f32 time);
s32 DemoActor_addNode(DemoActor *self, const simd::Octaword *name);     /* returns its number */
s32 DemoActor_findNode(const DemoActor *self, const simd::Octaword *name);
PoseTrack *DemoActor_getNode(DemoActor *self, s32 node);
PoseTrack *DemoActor_getNodeToChange(DemoActor *self, s32 node);
s32 DemoActor_addKey(DemoActor *self, s32 node, const PoseKey *key);
s32 DemoActor_addKeyByName(DemoActor *self, const simd::Octaword *node, const PoseKey *key);
s32 DemoActor_getLastKey(DemoActor *self, s32 node, PoseKey *out);
void DemoActor_getPoses(DemoActor *self, Pose *out, f32 time);          /* of all nodes */

void EffectTrack_construct(EffectTrack *self, const simd::Octaword *name, const simd::Octaword *effectName, s32 repeats);
void EffectTrack_update(EffectTrack *self, f32 time);
void FaceTrack_construct(FaceTrack *self, const simd::Octaword *name, const simd::Octaword *texture);
void FaceTrack_update(FaceTrack *self, f32 time);
void LightTrack_construct(LightTrack *self, const simd::Octaword *name, s32 kind, s32 mask);
void LightTrack_destruct(LightTrack *self);
void LightTrack_update(LightTrack *self, f32 time);
void PlaneTrack_construct(PlaneTrack *self, const simd::Octaword *name);
void PlaneTrack_draw(PlaneTrack *self, f32 time);
void FogTrack_construct(FogTrack *self);
void FogTrack_destruct(FogTrack *self);
void FogTrack_apply(FogTrack *self, f32 time);

void MotStream_construct(MotStream *self, const char *name);
void MotStream_destruct(MotStream *self);
void MotStream_clear(MotStream *self);
void MotStream_update(MotStream *self, f32 time);
void MotStream_dropOldKeys(MotStream *self, f32 time);
s32 MotStream_findActor(MotStream *self, const char *name);     /* number, or -1 */
s32 MotStream_getValue(MotStream *self, const simd::Octaword *name, s32 *value, f32 time);

/* ---- For the player of the demos (demos/realtime_demo) ---- */

/* setup: the file of the demo with the records that are needed at once. */
void motStream_start(const char *name, u8 *setup, bool isGallery);
void motStream_stop();
void motStream_clear();
void motStream_showTime(f32 time);
void motStream_dropOldKeys(f32 time);
void motStream_readRecords(u8 *records, u8 create, u8 addKeys);
u8 motStream_getCamera(CamKey *out, f32 time);
s32 motStream_getCameraNumber(f32 time);
void motStream_setCameraNumber(s32 camera);
s32 motStream_getValue(const simd::Octaword &name, s32 *value, f32 time);
s32 motStream_getFrameStep(f32 time);
void motStream_getVibration(s32 *heavy, s32 *lite, f32 time);
void motStream_setFrame(s32 frame);
s32 motStream_getFrame();
f32 motStream_getShadowHeight();
const simd::Octaword &motStream_getName();
s32 motStream_endsWhite();

/* ---- The settings of the script ---- */

void motStream_setPlayerWeapon(s32 weapon);
s32 motStream_getPlayerWeapon();
void motStream_setBlackInTime(f32 time);
f32 motStream_getBlackInTime();
void motStream_setWhiteOutTime(f32 time);
f32 motStream_getWhiteOutTime();
void motStream_setBgmStartTime(f32 time);
f32 motStream_getBgmStartTime();
void motStream_setGallery(u8 isGallery);
u8 motStream_isGallery();
}

#endif
