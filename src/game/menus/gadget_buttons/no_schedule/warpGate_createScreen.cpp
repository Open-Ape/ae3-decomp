/* matching device: a file of its own for the options -O2 -fno-schedule-insns, which give the order of the instructions. */
#include "game/menus/gadget_buttons.h"

enum { CAMERA_BYTES = 0xB0 };                   /* sizeof of WarpGateCamera */

extern "C" {
extern const void *WarpGateScreen_vtable[];
extern const volatile simd::Octaword NAME_warpGate_camera;      /* "WarpGateCamera" */
extern WarpGatePreview *warpGate_preview;

void *_Znwj(u32);
void cameras_add(WarpGateCamera *);           /* adds it to the entities (probably) */
void WarpGateCamera_construct(WarpGateCamera *, const simd::Octaword *name);

/* Makes the screen for the launcher of the gate (warpGateLauncher_create), and the camera that flies into the gate. The rest is made later,
 * by functions of tables/table_base. */
WarpGateScreen *warpGate_createScreen()
{
    /* matching device: the second one is not used; the two copies of the name are 64 bytes apart on the stack. */
    simd::Octaword names[3];

    WarpGateScreen *screen = (WarpGateScreen *)_Znwj(sizeof(WarpGateScreen));
    screen->wasActive = 0;
    screen->isActive = 0;
    screen->vtable = WarpGateScreen_vtable;
    /* matching device: volatile, and the first half in t7: both halves are read once, one after the other. */
    const volatile simd::Octaword *name = &NAME_warpGate_camera;
    screen->camera = 0;
    register u128 lo asm("t7") = name->lo;
    screen->hasCamera = false;
    u128 hi = name->hi;
    screen->isOpen = 0;
    names[0].hi = hi;
    names[0].lo = lo;
    screen->cameraName = names[0];

    WarpGateCamera *camera = (WarpGateCamera *)_Znwj(CAMERA_BYTES);
    names[2].lo = screen->cameraName.lo;
    register u128 half asm("t7") = screen->cameraName.hi;
    names[2].hi = half;
    WarpGateCamera_construct(camera, &names[2]);
    screen->camera = camera;
    cameras_add(camera);
    warpGate_preview = 0;
    return screen;
}
}
