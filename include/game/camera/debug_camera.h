#ifndef GAME_CAMERA_DEBUG_CAMERA_H
#define GAME_CAMERA_DEBUG_CAMERA_H

/*
 * What the people who made the game had for looking at its cameras: a camera that flies freely through the stage
 * (DebugCamera), a menu that lists all cameras, and a line of text with the values of the one in use.
 */

#include "game/camera/camera.h"
#include "game/camera/debug_menu.h"

#pragma interface   /* the table of virtual functions is in the data of the game */

/*
 * The camera "debug_camera", which the second controller moves while it is in use:
 *   left stick     moves it level with the ground     right stick   turns it
 *   R1, R2         up and down                        L3, R3        roll the picture; both together set it upright
 * Every stage has one, except when game_buildKind is 2.
 */
struct DebugCamera : Camera {
    f32 climb;                  /* 0x94: how far it goes up in this frame; grows while R1 is held */

    virtual ~DebugCamera();
    virtual void onSelect(Camera *previous);
    virtual void preDraw();
    virtual void update();
};                              /* 0xA0 */

/* The pages of the camera menu. */
enum CameraMenuPage {
    CAMERA_MENU_MAIN = 0,
    CAMERA_MENU_LIST = 1,           /* all cameras of the stage */
    CAMERA_MENU_AREA_CAMERAS = 2    /* the area cameras (areaCameraMenu_open, areaCameraMenu_update) */
};

extern "C" {
extern s32 cameraMenu_page;                     /* CameraMenuPage */
extern DebugMenuListener cameraPageListener;    /* goes back to the main page when a list closes */

/* The constructor of DebugCamera; the original has it twice, as every constructor. */
void DebugCamera_construct_base(DebugCamera *self, const simd::Octaword &name);
void DebugCamera_construct(DebugCamera *self, const simd::Octaword &name);
DebugCamera *DebugCamera_create();              /* the camera of a new stage; the caller adds it to the list */

void debugCamera_onStageStart();
void debugCamera_onStageEnd();
/* The second controller changes the camera; the line with its values. Every frame of a stage. */
void debugCamera_updateDisplay();
/* Whether the cameras draw the lines along which they look for walls and ground (a switch of the menu). */
bool debugCamera_showsTraces();

/* The camera menu. Nothing opens it any more. */
void cameraMenu_open();
void cameraMenu_openList();
void cameraMenu_update();
bool cameraMenu_isOpen();
}

#endif
