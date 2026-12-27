/*
 * The camera that the second controller flies through a stage (DebugCamera), the line of text with the values of the camera in
 * use, and the menu "camera adjustment" with a list of all cameras. include/game/camera/debug_camera.h says how it is used.
 */
#include "game/camera/debug_camera.h"
#include "game/camera/pad.h"
#include "game/camera/turns.h"
#include "name_compare.h"

extern "C" {
extern const simd::Octaword D_006DFD60;     /* "debug_camera" */
/* The texts of the menu are Japanese; this is what they say. */
extern const char D_006DFC98[];             /* a line of dashes */
extern const char D_006DFCB8[];             /* "camera list" and the picture of the button CIRCLE */
extern const char D_006DFCD0[];             /* "area camera list" and the same picture */
extern const char D_006DFCF0[];             /* "debug display" */
extern const char D_006DFD08[];             /* "angle to turn the camera" */
extern const char D_006DFD20[];             /* "turn the camera left" */
extern const char D_006DFD38[];             /* "turn the camera right" */
extern const char D_006DFD50[];             /* "camera adjustment" */
extern const char D_006DFD80[];             /* "%s: %s (%.1f/%.1f/%.1f)": name, position, three angles */

extern s32 debugCamera_displayFrames;       /* for so many frames the line with the values is still shown */
extern bool debugCamera_traces;
extern bool cameraMenu_opened;
extern s32 cameraMenu_turnAngle;            /* degrees; 90 at first */
extern const void *CameraMenuListener_vtable[];
extern const void *CameraPageListener_vtable[];
extern const void *DebugCamera_vtable[];

/* The page of the area cameras (area_camera.cpp). */
void areaCameraMenu_open(const DebugMenuListener *);
void areaCameraMenu_update();
Camera *radarCamera_find();                    /* the camera of the radar, or 0 without one */

/* Text in a corner of the picture. */
void *debugConsoles_get();
void *DebugConsoles_getConsole(void *, s32);
void Console_moveTo(void *, s32 x, s32 y);
void Console_print(void *, const char *format, ...);

simd::Octaword Octaword_fromText(const char *text);
f32 fastAtan(f32);                     /* arc tangent */
void *_Znwj(u32);
void _ZdlPv(void *);
f32 atan2f(f32, f32);
f32 sinf(f32);
f32 cosf(f32);
f32 camera_angleOf(f32 x, f32 y);
void debugCamera_step(s32 step);
}

/* A vector as text, "x y z w" or without w. */
struct VectorText { char text[64]; };
extern "C" VectorText VectorText_construct(u128 v, s32 withW);

#define DEGREES 0.01745329f     /* one degree in radians */

/* ---- The menu ---- */

/* cameraMenu_openList, which opens the list, is in debug_camera/menu/cameraMenu_openList.cpp. */

/* One frame of the list: CIRCLE changes to the marked camera. */
extern "C" void cameraMenu_updateList()
{
    if (pads_states.first.buttons.pressed & PAD_CIRCLE) {
        simd::Octaword name = Octaword_fromText(DebugMenu_getSelectedLabel(debugMenu_get()));
        if (cameras_find(&name))
            cameras_changeByName(&name, 0, 0.0f);
    }
}

/* A new stage: nothing is shown. */
extern "C" void debugCamera_onStageStart()
{
    debugCamera_displayFrames = 0;
}

extern "C" void debugCamera_onStageEnd()
{
}

extern "C" bool cameraMenu_isOpen()
{
    return cameraMenu_opened;
}

/* Turns the camera in use where it stands, by so many degrees to the right (or left, if negative); it looks level then. */
extern "C" void cameraMenu_turnCamera(s32 degrees)
{
    Camera *camera = cameras_getCurrent();
    simd::Vector eye, lookAt;
    eye = withW(camera->eye, 1.0f);
    lookAt = withW(camera->lookAt, 1.0f);
    f32 eyeX = lane(eye, 0), lookX = lane(lookAt, 0), eyeZ = lane(eye, 2), lookZ = lane(lookAt, 2);
    f32 x = eyeX - lookX;
    f32 z = eyeZ - lookZ;
    f32 squares = x * x + z * z;
    f32 distance = __builtin_sqrtf(squares);
    /* matching device: the four numbers stay in registers of their own until here. */
    asm("" : "+f"(distance) : "f"(eyeZ), "f"(lookZ));
    f32 backX = lane(eye, 0) - lane(lookAt, 0);
    f32 backZ = lane(eye, 2) - lane(lookAt, 2);
    asm("" : "+f"(backX) : "f"(eyeX), "f"(lookX));
    f32 angle = atan2f(backX, backZ) + (3.1415923f - (f32)degrees * DEGREES);
    f32 newX = sinf(angle) * distance;
    f32 newZ = cosf(angle) * distance;
    simd::Vector place;
    lane(place, 0).set(lane(eye, 0) + newX);
    lane(place, 1) = (f32)lane(eye, 1);
    lane(place, 2) = lane(eye, 2) + newZ;
    camera->lookAt = place;
}

/* Opens the menu "camera adjustment". Nothing calls it any more. */
extern "C" void cameraMenu_open()
{
    DebugMenuLines lines;
    const char *separator = D_006DFC98;
    DebugMenuItems_add(&lines, DebugMenuChoice(D_006DFCB8));
    DebugMenuItems_add(&lines, DebugMenuChoice(D_006DFCD0));
    DebugMenuItems_add(&lines, DebugMenuText(separator));
    DebugMenuItems_add(&lines, DebugMenuSwitch(D_006DFCF0, &debugCamera_traces));
    DebugMenuItems_add(&lines, DebugMenuText(separator));
    DebugMenuItems_add(&lines, DebugMenuNumber(D_006DFD08, &cameraMenu_turnAngle, 0x80000000, 0x7FFFFFFF, 1));
    DebugMenuItems_add(&lines, DebugMenuChoice(D_006DFD20));
    DebugMenuItems_add(&lines, DebugMenuChoice(D_006DFD38));
    DebugMenu_push(debugMenu_get(), 12, 30, 160, 240, &lines);
    DebugMenu_onWindowClose(debugMenu_get(), DebugMenuListener(CameraMenuListener_vtable));
    DebugMenu_setTitle(debugMenu_get(), D_006DFD50);
    cameraMenu_opened = true;
    cameraMenu_page = CAMERA_MENU_MAIN;
}

/* One frame of the open menu: does what the line says that is chosen with CIRCLE, or runs the list that is open. */
extern "C" void cameraMenu_update()
{
    if (cameraMenu_page == CAMERA_MENU_MAIN) {
        /* matching device: the number of the page is a variable that lives across the calls. */
        s32 list = CAMERA_MENU_LIST;
        if (pads_states.first.buttons.pressed & PAD_CIRCLE) {
            switch (DebugMenu_getSelected(debugMenu_get())) {
            case 0:
                cameraMenu_page = list;
                cameraMenu_openList();
                break;
            case 1:
                cameraMenu_page = CAMERA_MENU_AREA_CAMERAS;
                areaCameraMenu_open(&cameraPageListener);
                break;
            case 6:
                cameraMenu_turnCamera(-cameraMenu_turnAngle);
                break;
            case 7:
                cameraMenu_turnCamera(cameraMenu_turnAngle);
                break;
            }
        }
    } else if (cameraMenu_page == CAMERA_MENU_LIST) {
        cameraMenu_updateList();
    } else if (cameraMenu_page == CAMERA_MENU_AREA_CAMERAS) {
        areaCameraMenu_update();
    }
}

/* ---- The line with the values of the camera ---- */

struct NameVectors {
    VecWords half[2];           /* matching device: with vectors in place of integers the copy may move behind the flag's store */
    NameVectors(const NameVectors &from) { half[0] = from.half[0]; half[1] = from.half[1]; }
};
/* The name of the debug camera. The names of the function and of its object are those that the list of symbols knows. */
inline const simd::Octaword &GetD_00772120()
{
    static NameVectors s = (const NameVectors &)D_006DFD60;
    return (const simd::Octaword &)s;
}
static inline const simd::Octaword &debugCameraName() { return GetD_00772120(); }

static inline f32 toDegrees(f32 radians) { return radians * 57.295776f; }

/*
 * Every frame of a stage: L2 and L1 of the second controller change to the next camera of the list and to the one before. For
 * 300 frames after that the name, the position and the angles (pitch, yaw, roll) of the camera in use are printed; for the
 * debug camera without end.
 */
extern "C" void debugCamera_updateDisplay()
{
    if (pads_states.second.buttons.pressed & PAD_L2)
        debugCamera_step(1);
    else if (pads_states.second.buttons.pressed & PAD_L1)
        debugCamera_step(-1);

    if (debugCamera_displayFrames > 0) {
        Camera *camera = cameras_getCurrent();
        Vec eye = (Vec)cameras_getEye();
        Vec backward = normalized(subtract(eye, (Vec)cameras_getTarget()));
        u128 direction = (u128)backward;
        f32 yaw = camera_angleOf(getZ(direction), getX(direction));
        Vec level = turn(rotationY(-yaw), (Vec)direction);
        u128 turned = (u128)level;
        f32 pitch = camera_angleOf(getZ(turned), -getY(turned));
        f32 roll = cameras_getCurrent()->roll;
        void *text = DebugConsoles_getConsole(debugConsoles_get(), 2);
        Console_moveTo(text, 12, 0x178);
        Console_print(text, D_006DFD80, &camera->name, VectorText_construct(withW(camera->eye, 1.0f), 1).text,
                      toDegrees(pitch), toDegrees(yaw), toDegrees(roll));

        const simd::Octaword &name = debugCameraName();
        /* matching device: the answer is a number that is inverted at the end. */
        s32 same = 0;
        if (sameNameAsm4(camera->name.lo, name.lo))
            same = sameName(camera->name.hi, name.hi) != 0;
        asm("xori %0,%0,1" : "+r"(same));
        s32 other = same;
        if (other)
            debugCamera_displayFrames--;
    }
}

/* ---- DebugCamera ---- */

extern "C" void DebugCamera_construct_base(DebugCamera *self, const simd::Octaword &name)
{
    Camera_construct_base(self, name);
    self->climb = 0;
    *(const void ***)self = DebugCamera_vtable;
}

extern "C" void DebugCamera_construct(DebugCamera *self, const simd::Octaword &name)
{
    Camera_construct_base(self, name);
    self->climb = 0;
    *(const void ***)self = DebugCamera_vtable;
}

DebugCamera::~DebugCamera() {}

/* It begins where the camera before it stood. */
extern "C" void DebugCamera_onSelect(DebugCamera *self, Camera *previous)
{
    self->eye = cameras_getEye();
    self->lookAt = cameras_getTarget();
    self->roll = previous->roll;
}

extern "C" void DebugCamera_preDraw(DebugCamera *)
{
}

/* DebugCamera_update, which moves it, is in debug_camera/DebugCamera_update.cpp. */

/* Makes the camera for a new stage; the caller puts it into the list of cameras. */
extern "C" DebugCamera *DebugCamera_create()
{
    DebugCamera *self = (DebugCamera *)_Znwj(sizeof(DebugCamera));
    DebugCamera_construct(self, debugCameraName());
    return self;
}

extern "C" bool debugCamera_showsTraces()
{
    return debugCamera_traces;
}

/* Begins and ends the life of cameraPageListener: once before main, and once at the end of the program. */
extern "C" void debugCamera_initStatics(s32 construct, s32 priority)
{
    /* matching device: both conditions in one test, as the compiler makes them for its own functions of this kind. */
    s32 otherPriority = priority ^ 0xFFFF;
    if ((otherPriority | (construct ^ 1)) == 0)
        cameraPageListener.vtable = CameraPageListener_vtable;
    if ((otherPriority | construct) == 0)
        cameraPageListener.vtable = DebugMenuAction_vtable;
}

/* The angle of the direction (x, y), counted from the x axis: -pi to pi. */
extern "C" f32 camera_angleOf(f32 x, f32 y)
{
    f32 angle;
    if (x == 0.0f) {
        angle = y < 0.0f ? -1.5707964f : 1.5707964f;
    } else {
        angle = fastAtan(y / x);
        if (x < 0.0f)
            angle += y < 0.0f ? -3.1415927f : 3.1415927f;
    }
    return angle;
}

/* ---- What happens when the pages of the menu close ---- */

/* The main page: the menu is not open any more. */
extern "C" void CameraMenuListener_delete(DebugMenuListener *self)
{
    self->vtable = DebugMenuAction_vtable;
    _ZdlPv(self);
}

extern "C" void CameraMenuListener_destruct(DebugMenuListener *self)
{
    self->vtable = DebugMenuAction_vtable;
}

extern "C" DebugMenuListener *CameraMenuListener_clone(DebugMenuListener *)
{
    DebugMenuListener *copy = (DebugMenuListener *)_Znwj(sizeof(DebugMenuListener));
    copy->vtable = CameraMenuListener_vtable;
    return copy;
}

extern "C" void CameraMenuListener_onClose(DebugMenuListener *)
{
    cameraMenu_opened = false;
}

/* Changes to a camera further on in the list (1) or further back (-1); the camera of the radar is left out. */
extern "C" void debugCamera_step(s32 step)
{
    s32 count = cameras_getCount();
    s32 index = cameras_getIndex(&cameras_getCurrent()->name);
    for (s32 i = 0; i < count; ++i) {
        bool useful = true;
        index = (count + index + step) % count;
        Camera *camera = cameras_get(index);
        if (radarCamera_find()) {
            Camera *radar = radarCamera_find();
            bool same = sameName(camera->name.lo, radar->name.lo) && sameName(camera->name.hi, radar->name.hi);
            useful = !same;
        }
        if (useful) {
            cameras_changeByName(&camera->name, 0, 0.0f);
            debugCamera_displayFrames = 300;
            break;
        }
    }
}

extern "C" void debugCamera_runInitStatics()
{
    debugCamera_initStatics(1, 0xFFFF);
}

extern "C" void debugCamera_destroyStatics()
{
    debugCamera_initStatics(0, 0xFFFF);
}

/* A list of cameras: back to the main page. */
extern "C" void CameraPageListener_delete(DebugMenuListener *self)
{
    self->vtable = DebugMenuAction_vtable;
    _ZdlPv(self);
}

extern "C" void CameraPageListener_destruct(DebugMenuListener *self)
{
    self->vtable = DebugMenuAction_vtable;
}

extern "C" DebugMenuListener *CameraPageListener_clone(DebugMenuListener *)
{
    DebugMenuListener *copy = (DebugMenuListener *)_Znwj(sizeof(DebugMenuListener));
    copy->vtable = CameraPageListener_vtable;
    return copy;
}

extern "C" void CameraPageListener_onClose(DebugMenuListener *)
{
    cameraMenu_page = CAMERA_MENU_MAIN;
}
