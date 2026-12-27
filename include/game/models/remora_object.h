#ifndef GAME_MODELS_REMORA_OBJECT_H
#define GAME_MODELS_REMORA_OBJECT_H

/*
 * Model: one thing that is drawn: a monkey, a door, a piece of the scenery. It stands somewhere in the world, has up to three
 * levels of detail of one shape (I3dModel), an Animator that moves its nodes, and what else belongs to its nodes: points,
 * bodies for hits and for bumping, other models that hang on it. (The original class is called Object: see below.)
 *
 *   Model *model = Scene_createModel(scene, "door", matrix, 0);    from the files that are loaded; the scene owns it
 *   Model_setMatrix(model, &matrix)                                once in each frame in which it moves
 *   Model_draw                                                     the scene calls it, for each camera
 *   Scene_deleteModel(scene, model)
 *
 * Figures do not use it directly: Puppet has one and passes most of these functions on.
 *
 * All models of the same type share the data of the graphics library. What is different for one of them (another texture, a
 * hidden part, a texture that moves, a color) stands in its ModelOverrides. Model_draw writes that into the shared data, draws,
 * and puts back what was there.
 *
 * RemoraObject: another model that hangs on a Model and has nodes with the same names: a weapon in the hand, clothes, hair. It
 * has no place and no animation of its own, but takes the matrices of the nodes. A remora is a fish that sticks to a bigger one.
 *
 * SceneOccluders: big flat things of a stage that hide what is behind them.
 *
 * screenFade_...: what is laid over the whole picture: black and white fades, black bars, a spiral, and wipes.
 *
 * Original names: RemoraObjectImpl, RemoraObjectImpl::updateAnim, and Object for Model: the executable has the signature
 * RemoraObjectImpl::RemoraObjectImpl(const simd::Octaword&, Object*). All other names are ours.
 */

#include "game/types.h"
#include "game/models/i3d.h"

struct Animator;                /* game/models/animator.h */
struct FogData;                 /* game/models/scene.h */
struct RenderContext;           /* a queue of things to draw; renderContexts is the table of them */
struct ModelMarks;              /* points on the nodes, by name */
struct ModelShapes;             /* bodies on the nodes, for hits */
struct ModelCollision;          /* what others bump into */
struct Model;
struct RemoraObjectImpl;
struct ModelOverridesImpl;
struct OccluderList;

/* What kind of data a model has. The game knows only one: with another number the functions do nothing. */
enum ModelFormat {
    MODEL_FORMAT_I3D = 0
};

/* Model::playMode */
enum ModelPlayMode {
    MODEL_TIME_SET = 0,         /* others set the time (Model_setTime) */
    MODEL_TIME_RUNS = 1         /* each Model_draw adds the length of a frame times rate */
};

/* For Model_setBillboard. */
enum ModelBillboard {
    BILLBOARD_OFF = 0,
    BILLBOARD_FULL = 1,         /* the node faces the camera; nodes named "prg_billXYZ_..." */
    BILLBOARD_UPRIGHT = 2       /* it only turns around the y axis; "prg_billY_..." */
};

/* Up to this many levels of detail can be used: Animator has places for the matrices of the levels 1 and 2. */
struct ModelLevels {
    s32 count;
    s32 unknown_04;             /* 0 in every call; Model keeps it */
};

/* One more model that hangs on a Model. The Model has a list of them. The object is only a pointer to its data. */
struct RemoraObject {
    RemoraObjectImpl *impl;
};

/* What is different for one Model in the data that it shares with others. Model_getOverrides makes it when it is first needed. */
struct ModelOverrides {
    ModelOverridesImpl *impl;
};

struct Model {
    simd::Octaword name;        /* 0x00: its type, with _1, _2, ... if the scene has several */
    s64 mask;                   /* 0x20: drawn if the mask of the scene has one of these bits; -1 at the start */
    s32 format;                 /* 0x28: ModelFormat */
    s32 unknown_2C;
    bool shown;                 /* 0x30 */
    bool unknown_31;            /* 0x31: not touched here */
    bool culls;                 /* 0x32: it is left out when the camera does not see it; false at the start */
    bool isLit;                 /* 0x33: by the lights at its place; false: by white light */
    bool hasFog;                /* 0x34: the fog of the scene counts for it */
    bool isVisible;             /* 0x35: false: not drawn either, and its nodes are not worked out */
    f32 drawScale;              /* 0x38: size of what is drawn; nothing else depends on it */
    I3dModel *levels;           /* 0x3C: the levels of detail, the finest first */
    s32 levelCount;             /* 0x40 */
    s32 unknown_44;             /* 0x44: ModelLevels::unknown_04 */
    Matrix matrix;              /* 0x50: where it stands */
    simd::Vector position;      /* 0x90: these three only count for Model_setPosition, _setRotation and _setScale */
    simd::Vector rotation;      /* 0xA0: radians around x, y and z */
    simd::Vector scale;         /* 0xB0 */
    simd::Vector sphere;        /* 0xC0: the ball around it: the middle in the space of the model, the radius in the last lane */
    simd::Vector boxMin;        /* 0xD0 */
    simd::Vector boxMax;        /* 0xE0 */
    f32 time;                   /* 0xF0: seconds. The graphics library gets it with the model, probably for materials that change. */
    f32 rate;                   /* 0xF4: speed of the time, 1 at the start */
    s32 playMode;               /* 0xF8: ModelPlayMode */
    Animator *animator;         /* 0xFC: 0 until it has a level of detail */
    ModelShapes *shapes;        /* 0x100: this and the next two are made when somebody asks for them */
    ModelCollision *collision;  /* 0x104 */
    ModelMarks *marks;          /* 0x108 */
    RemoraObject *attached;     /* 0x10C: the first of a list, or 0 */
    ModelOverrides *overrides;  /* 0x110: 0: it is drawn as its data says */
    s32 order;                  /* 0x114: models with a greater number are drawn first; 1000 at the start */
    s32 lightMask;              /* 0x118: which lights shine on it: LightSet::mask; 1 at the start */

    Model();
    ~Model();                   /* does nothing: call Model_clear before */
};                              /* 0x120 */

/* All occluders of a scene, and what was hidden when they were last updated. */
struct SceneOccluders {
    OccluderList *impl;
};

/* A value from 0 to 1 that moves by the same step in each frame. */
struct ScreenFadeValue {
    f32 value;
    f32 step;
};

/* What lies over the whole picture. There is one of it: screenFade. */
struct ScreenFade {
    s32 busy;                   /* 0x00: 2 while something moves, then it counts down to 0 */
    bool isWhite;               /* 0x04: the last fade to a color was to white */
    ScreenFadeValue bars;       /* 0x08: the bars at the top and the bottom, for demos: 0 none, 1 solid */
    s32 red, green, blue;       /* 0x10: of the fade: 0 or 255 */
    ScreenFadeValue cover;      /* 0x1C: 1: the picture is all color */
    ScreenFadeValue spiral;     /* 0x24: a black spiral that grows from the middle; at 1 the picture is black */
    u8 wipe;                    /* 0x2C: a transition with a picture, see screen/wipe; it has no data in here */
};                              /* 0x30 */

extern "C" {
/* --- Making and removing. Scene_createModel does all of it. --- */
/* Makes room for the levels of detail. false if the model has levels already. */
bool Model_createLevels(Model *self, const ModelLevels *levels);
/* data: what I3dManager has for this level. The first level also makes the animator. */
u8 Model_setLevel(Model *self, s32 level, I3dModelData *data, s32 format);
/* The distances from the camera between which a level is drawn. */
void Model_setLevelRange(Model *self, s32 level, f32 nearest, f32 farthest);
/* Model_getLevel, which returns one of them, stands in i3d.h. */
/* Deletes all that belongs to the model; then it is as after its constructor. */
s32 Model_clear(Model *self);

/* --- Place --- */
s32 Model_setMatrix(Model *self, const Matrix *matrix);
/* Three other ways to say where it stands. They work together, but Model_setMatrix does not change them. Radians. */
s32 Model_setPosition(Model *self, f32 x, f32 y, f32 z);
s32 Model_setRotation(Model *self, f32 x, f32 y, f32 z);
s32 Model_setScale(Model *self, f32 x, f32 y, f32 z);

/* --- Drawing --- */
/* Queues the model with all that hangs on it. usesDrawScale: with Model::drawScale; the small screens draw without it. The
 * distances for the levels of detail are divided by detailScale. false if the model is not shown. */
bool Model_draw(Model *self, RenderContext *context, bool usesDrawScale, f32 detailScale);
/* The matrix with which it is drawn. */
Matrix Model_getDrawMatrix(const Model *self, bool usesDrawScale);
/* Model::time, in seconds. The motions have their own times: Animator_setTime. */
s32 Model_setTime(Model *self, f32 seconds);

/* --- What belongs to its nodes; each is made in the first call --- */
ModelShapes *Model_getShapes(Model *self);
ModelCollision *Model_getCollision(Model *self);
ModelMarks *Model_getMarks(Model *self);

/* --- Models that hang on it, by the name of their type. 0 if there is no such model. --- */
s32 Model_attach(Model *self, const simd::Octaword *type);
s32 Model_detach(Model *self, const simd::Octaword *type);
s32 Model_showAttached(Model *self, const simd::Octaword *type, u8 shown);

/* --- What is different for this model alone. color: red, green, blue from 0 to 1. --- */
/* Mixes the ambient light on it with a color. share: 0 only the light, 1 only the color. */
void Model_setTint(Model *self, u128 color, f32 share);
void Model_setTintColor(Model *self, u128 color);
void Model_setTintShare(Model *self, f32 share);
void Model_enableTint(Model *self, u8 enabled);
s32 Model_hasTint(Model *self);
/* Mixes the finished picture of it with a color, whatever the distance. density: 0 to 1. */
void Model_setFog(Model *self, u128 color, f32 density);
void Model_setFogColor(Model *self, u128 color);
void Model_setFogDensity(Model *self, f32 density);
void Model_enableFog(Model *self, u8 enabled);
s32 Model_hasFogOfItsOwn(Model *self);
/* It is drawn into another queue (index in renderContexts): before or behind other things. */
void Model_setContext(Model *self, s32 context);
s32 Model_hasContext(Model *self);
s32 Model_getContext(Model *self);
void Model_clearContext(Model *self);
/* Exchanges a texture for another one, by names or numbers of the texture database. A second call with the same texture replaces
 * the first. ...From: only in this level of detail and the coarser ones. ...In: only in one material. 0 if a name is unknown. */
u8 Model_replaceTexture(Model *self, const simd::Octaword *texture, const simd::Octaword *other);
u8 Model_replaceTextureFrom(Model *self, const simd::Octaword *texture, const simd::Octaword *other, s32 level);
u8 Model_replaceTextureIn(Model *self, const simd::Octaword *texture, const simd::Octaword *other,
                          const simd::Octaword *material, s32 level);
u8 Model_replaceTextureNumber(Model *self, s32 texture, s32 other);
u8 Model_replaceTextureNumberFrom(Model *self, s32 texture, s32 other, s32 level);
u8 Model_replaceTextureNumberIn(Model *self, s32 texture, s32 other, const simd::Octaword *material, s32 level);
void Model_restoreTextures(Model *self);
/* Moves (x, y; 1 = its whole size) or turns (x, y, z; radians) the texture in one layer of a material. */
void Model_setTextureOffset(Model *self, const simd::Octaword *material, s32 layer, u128 offset);
void Model_setTextureRotation(Model *self, const simd::Octaword *material, s32 layer, u128 angles);
void Model_showShape(Model *self, const simd::Octaword *shape, u8 shown);
/* mode: ModelBillboard. */
void Model_setBillboard(Model *self, const simd::Octaword *node, s32 mode);
/* Makes billboards of the nodes whose names ask for it. Returns how many. Scene_createModel calls it. */
s32 Model_createBillboards(Model *self);
/* Makes the simulations for the nodes that the program moves ("prg_spring_...", AnimSim_create). Returns how many. */
s32 Model_createSimulations(Model *self);
ModelOverrides *Model_getOverrides(Model *self);
/* The ambient light after the tint. */
u128 ModelOverrides_mixTint(ModelOverrides *self, u128 light);
/* The fog of the model as the drawing functions take it. */
void ModelOverrides_getFog(ModelOverrides *self, FogData *out);

/* --- RemoraObject --- */
/* To be called when nodes were added to the model: the next drawing looks for the nodes again. */
void RemoraObject_updateAnim(RemoraObject *self) throw();

/* --- Occluders of a scene --- */
void SceneOccluders_construct(SceneOccluders *self);
void SceneOccluders_destruct(SceneOccluders *self);
/* The part "occ" of the files of a stage. */
void SceneOccluders_load(SceneOccluders *self, const u8 *data);
/* Works out what is hidden for a camera: view is its data in the graphics library, eye its place. */
void SceneOccluders_update(SceneOccluders *self, void *view, u128 eye);
/* Whether something of a ball (radius in the last lane) can be seen, for a model that stands there. */
s32 SceneOccluders_isVisible(SceneOccluders *self, const Matrix *matrix, const simd::Vector *sphere);

/* --- The whole picture. Times in seconds; 0: at once. --- */
extern ScreenFade *screenFade;
void screenFade_create();
void screenFade_delete();
void screenFade_update();                               /* once in each frame */
void screenFade_draw();
/* Whether something still moves, and for two frames after that. */
s32 screenFade_isBusy();
void screenFade_toBlack(f32 seconds);
void screenFade_fromBlack(f32 seconds);
void screenFade_toWhite(f32 seconds);
void screenFade_fromWhite(f32 seconds);
void screenFade_fromLast(f32 seconds);                  /* from white after screenFade_toWhite, otherwise from black */
/* The black bars of the demos. They come within half a second, or at once, and go in half a second. */
void screenFade_showBars(u8 atOnce);
void screenFade_hideBars();
void screenFade_removeBars();                           /* at once */
}

#endif
