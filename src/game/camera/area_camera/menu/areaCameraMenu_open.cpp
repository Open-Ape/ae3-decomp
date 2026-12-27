/*
 * The list of areas of the camera menu (../../area_camera.cpp).
 * matching device: -fforce-addr keeps the address of the lines in a register.
 */
#include "game/camera/area_camera.h"

extern "C" {
extern const char D_00709918[];             /* "default camera" in Japanese */
extern bool areaCameraMenu_marksCurrent;
void areaCameraMenu_showCurrent() throw();
}

/* Opens the list when the second line of the camera menu is chosen: the normal settings, then all areas of the stage. The
 * listener is the one of the camera menu, which goes back to its main page. */
extern "C" void areaCameraMenu_open(const DebugMenuListener *listener)
{
    DebugMenuLines lines;
    DebugMenuItems_add(&lines, DebugMenuChoice(D_00709918));
    s32 count = areaCameras.finish - areaCameras.start;
    for (s32 i = 0; i < count; ++i)
        DebugMenuItems_add(&lines, DebugMenuChoice((const char *)&areaCameras.start[i].name));
    DebugMenu_push(debugMenu_get(), 24, 44, 200, 280, &lines);
    DebugMenu_onWindowClose(debugMenu_get(), *listener);
    areaCameraMenu_marksCurrent = true;
    areaCameraMenu_showCurrent();
}
