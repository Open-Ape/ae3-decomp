#ifndef GAME_CAMERA_AREA_CAMERA_H
#define GAME_CAMERA_AREA_CAMERA_H

/*
 * Area cameras: places of a stage in which the camera that follows the player stands differently, for example further away in
 * a wide hall. They are no cameras of their own, only other settings (CameraSettings) for the player's camera.
 *
 * A stage marks such a place with a box whose name begins with "camparam"; the row of the same name in MainCameraParam.exdb has
 * the settings. The object "AreaCamera" (AreaCameraEntity, one for each stage) collects the boxes when it is made. Then in
 * every frame:
 *
 *   preDraw     no area counts any more; the boxes of all areas are entered for hit tests
 *   onTouch     the player is in one of the boxes: this area counts until the next preDraw
 *   the camera  asks the request of the entity (AreaCameraRequest) and, if an area counts, takes over its settings
 *
 * The rest of the file is a page of the developers' camera menu (debug_camera.h) in which the settings can be changed.
 */

#include "game/collision/stage_object.h"
#include "game/camera/follow_camera.h"
#include "game/camera/debug_menu.h"
#include "game/collision/geometry.h"
#include "game/entity/AreaCameraEntity.h"

/* One area. */
struct AreaCamera {
    CameraSettings settings;    /* 0x00: from the row of MainCameraParam.exdb with this name */
    u8 pad68[0x70 - 0x68];
    simd::Octaword name;        /* 0x70: "camparam..." */
    simd::Vector position;      /* 0x90: the middle of the box */
    simd::Vector size;          /* 0xA0: its whole edges */
    simd::Vector axes[4];       /* 0xB0: how it is turned: the rows of a Matrix */
    s32 kind;                   /* 0xF0: StageObjectShape */
    s32 index;                  /* 0xF4: its place in areaCameras; also the number of its shape for hit tests */
    u8 padF8[0x100 - 0xF8];
};                              /* 0x100 */

/* The areas of a stage: a std::vector<AreaCamera>. */
struct AreaCameraList {
    AreaCamera *start, *finish, *limit;
};

/* Looks through the objects of the stage for area cameras. */
struct AreaCameraCollector {
    AreaCameraEntity *owner;    /* 0x04: its link.f10 counts the areas */

    virtual void visit(const StageObject *object);
    /* 0x04, 0x08: the destructor, and the one that also frees the object */
};

/*
 * The request of the area cameras to the player's camera: AreaCameraEntity::link. It is in the list Camera::requests like a
 * CameraRequest (game/player/states.h) and has the first four of its virtual functions:
 *   0x00 isActive, 0x04 CameraRequest_restoreSettings (back to the normal settings), 0x08 CameraRequest_run (calls apply with the camera), 0x0C apply
 */
typedef AreaCameraLink AreaCameraRequest;

/* In the list of requests; a state of the player or a gadget with a higher priority wins over the area. */
enum { AREA_CAMERA_PRIORITY = 200 };

/* The pages of the menu of the area cameras. */
enum AreaCameraMenuPage {
    AREA_CAMERA_MENU_LIST = 0,      /* the normal settings and all areas */
    AREA_CAMERA_MENU_SETTINGS = 1,  /* the settings of one of them, as sliders */
    AREA_CAMERA_MENU_TEST = 2       /* the game goes on, so that the settings can be tried */
};

extern "C" {
extern AreaCameraList areaCameras;
extern s32 areaCameras_current;     /* the index of the area in which the player is, or -1 */

AreaCameraEntity *AreaCameraEntity_create();        /* when the player is made */

/* The menu: opens the list; the listener hears when it closes. */
void areaCameraMenu_open(const DebugMenuListener *listener);
void areaCameraMenu_update();                       /* every frame while one of its pages is open */
}

#endif
