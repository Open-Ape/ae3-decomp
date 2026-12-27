#ifndef GAME_MODELS_I3D_MANAGER_H
#define GAME_MODELS_I3D_MANAGER_H

/*
 * The frame of the graphics library: its start, the render contexts, the camera, and the file of a model (I3dModel in i3d.h).
 *
 * One frame, as the main loop does it: i3dManager_beginFrame, renderContexts_use for each context that is needed,
 * renderContexts_open, then the game runs and draws, i3dManager_endFrame, renderContexts_clear, i3dManager_show.
 *
 * A render context is a queue of drawing commands. The contexts are drawn in the order of their numbers, so the number decides
 * what covers what: 0 is the scene, 10 has its color filter and weather, 11 comes after both (semitransparent models of the
 * stage, effects over the picture), 13 is for menus and tutorials.
 */

#include "game/types.h"
#include "game/models/i3d.h"

struct I3dRender;               /* the render object of the library, 0x70F0 bytes */
struct RenderContext;           /* a queue of drawing commands */

/* What the camera is set to. */
struct CameraLens {
    f32 nearest, farthest;      /* 0x00: distances; what is nearer or farther is not drawn */
    f32 left, right;            /* 0x08: the sides of the view at the nearest distance, see CameraLens_update */
    f32 bottom, top;            /* 0x10 */
    f32 depthNearest;           /* 0x18: values of the depth buffer, 16770000 and 1 */
    f32 depthFarthest;          /* 0x1C */
    f32 firstX, lastX;          /* 0x20: the picture in pixels */
    f32 firstY, lastY;          /* 0x28 */
    f32 offsetX, offsetY;       /* 0x30: its left upper corner in the coordinates of the graphics chip, whose middle is 2048 */
    u8 unknown_38[8];
    Matrix used;                /* 0x40: from the world to the camera as the last update took it over */
    Matrix wanted;              /* 0x80: as lookAt set it */
    simd::Vector position;      /* 0xC0 */
    simd::Vector target;        /* 0xD0 */
    simd::Vector up;            /* 0xE0 */
    f32 heightRatio;            /* 0xF0: height of the picture divided by its width: 0.75 */
    f32 angle;                  /* 0xF4: of the view from side to side, in degrees */
    u8 isWide;                  /* 0xF8: the view grows to the sides if the player has set a wide screen */
};                              /* 0x100 */

/* The matrices the library makes from the lens. They lie in the memory of the frame: only good until the frame ends. */
struct CameraView {
    u8 unknown_000[0xE0];
    Matrix toCamera;            /* 0x0E0: from the world to the space of the camera */
    u8 unknown_120[0x140];
    Matrix toScreen;            /* 0x260 */
    u8 unknown_2A0[0x40];
    Matrix toSides;             /* 0x2E0: distances of a point from the four side planes; negative: outside */
};

/* A camera. Change it with the functions, then call SceneCamera_update before drawing with it. */
struct SceneCamera {
    CameraLens *lens;           /* 0x00 */
    CameraView *view;           /* 0x04 */
};

class I3dManager {
public:
    /* Starts the library and takes 3 MB of memory for the drawing commands. */
    static void initialize();
};

extern "C" {
extern I3dRender *i3dRender;

void i3dManager_terminate();
void i3dManager_beginFrame();
/* Closes the drawing commands of the frame. After that the jobs run. */
void i3dManager_endFrame();
/* Waits until the last picture is finished, then lets the graphics chip draw this one. */
void i3dManager_show();
/* function is called at the end of each frame until it returns 1. Nothing in the game does that. */
void i3dManager_addJob(s32 (*function)(void *), void *argument);
s32 i3dManager_getTrashSize();
/* The graphics memory has 512 pages; the pictures lie in front, the textures behind. */
s32 i3dManager_getTexturePage();
s32 i3dManager_getTexturePageCount();

void renderContexts_create(s32 count);
void renderContexts_delete();
void renderContexts_clear();
void renderContexts_use(s32 index);
void renderContexts_open();

/* --- A model at one level of detail --- */

void I3dModel_construct(I3dModel *self);
void I3dModel_destruct(I3dModel *self);
/* data: the file of the model. Stops the program if it is 0 or not a model. */
s32 I3dModel_setData(I3dModel *self, I3dModelData *data, const simd::Octaword *name);

/* --- The camera --- */

void SceneCamera_construct(SceneCamera *self);
void SceneCamera_destruct(SceneCamera *self);
/* roll: turns the picture, in radians. */
void SceneCamera_lookAt(SceneCamera *self, u128 position, u128 target, u128 up, f32 roll);
void SceneCamera_setLens(SceneCamera *self, f32 angle, f32 nearest, f32 farthest);
void SceneCamera_setAngle(SceneCamera *self, f32 angle);
f32 SceneCamera_getAngle(SceneCamera *self);
void SceneCamera_setHeightRatio(SceneCamera *self, f32 ratio);
f32 SceneCamera_getHeightRatio(SceneCamera *self);
void SceneCamera_setWide(SceneCamera *self, s32 isWide);
/* A picture of another size, in the middle of the space of the graphics chip: for pictures that become textures. */
void SceneCamera_setSize(SceneCamera *self, s32 width, s32 height);
void SceneCamera_setPlaceOnScreen(SceneCamera *self, s32 x, s32 y);
void SceneCamera_centerOnScreen(SceneCamera *self);
void SceneCamera_update(SceneCamera *self);
Matrix *SceneCamera_getMatrix(SceneCamera *self);
simd::Vector *SceneCamera_getPosition(SceneCamera *self);
simd::Vector *SceneCamera_getTarget(SceneCamera *self);
f32 SceneCamera_getZoom(SceneCamera *self);
/* sphere: with the radius in the last lane. depth gets its distance along the view and may be 0. */
bool SceneCamera_isVisible(SceneCamera *self, simd::Floats sphere, f32 *depth);
/* x and y are the place in the picture, in the coordinates of the graphics chip. */
simd::Floats SceneCamera_toScreen(SceneCamera *self, simd::Floats point);
f32 SceneCamera_getDepth(SceneCamera *self, simd::Floats point);
}

#endif
