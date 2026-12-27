/*
 * The list of cameras of the camera menu (../../debug_camera.cpp).
 * matching device: -fforce-addr keeps the address of the lines in a register.
 */
#include "game/camera/debug_camera.h"

extern "C" {
extern const char D_006DFC70[];     /* "camera list (total: %d)" in Japanese */
int sprintf(char *, const char *, ...) throw();
}

/* Opens the list of all cameras, when the menu's first line is chosen; the camera in use is marked. */
extern "C" void cameraMenu_openList()
{
    cameraMenu_page = CAMERA_MENU_LIST;
    DebugMenuLines lines;
    s32 count = cameras_getCount();
    for (s32 i = 0; i < count; ++i) {
        Camera *camera = cameras_get(i);
        if (camera)
            DebugMenuItems_add(&lines, DebugMenuChoice((const char *)&camera->name));
    }
    char title[64];
    sprintf(title, D_006DFC70, count);
    DebugMenu_push(debugMenu_get(), 16, 36, 200, 280, &lines);
    DebugMenu_onWindowClose(debugMenu_get(), cameraPageListener);
    DebugMenu_setTitle(debugMenu_get(), title);
    if (count > 0) {
        s32 used = cameras_getIndex(&cameras_getCurrent()->name);
        DebugMenu_select(debugMenu_get(), used);
    }
}
