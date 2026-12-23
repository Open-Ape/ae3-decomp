// cameraKeeper::cameraKeeper() (name from the game's own debug text at 0x006C3FB0): makes the camera track of a cinema
// scene and the list that says which camera is on, both with one entry per frame. Both copies of the constructor and
// of the destructor come from here. The names of the members are inferred: from the names of the two allocations and
// from what func_001151C0, func_001151E4 and func_0011591C do with them.
#include "cinema_clock.h"

struct Vector { s128 q; Vector() {} };

struct Camera {
    Vector eye, target;
    f32 fieldOfView; /* in degrees */
};

/* The camera of one frame. It is always 8 units above the ground. */
struct CameraKey {
    f32 x, z;
    f32 targetX, targetY, targetZ;
    f32 fieldOfView;
};

enum { CAMERAS = 1 };

class cameraKeeper {
public:
    cameraKeeper();
    ~cameraKeeper();

    u8 pad00[0x10];
    Camera cameras[CAMERAS];
    s32 current; /* number of the camera in use */
    CameraKey *tracks[CAMERAS];
    s8 *switchData; /* the number of the camera for each frame */
};

extern "C" {
extern const char D_006C3FB0[]; /* "cameraKeeper::cameraKeeper()" */
extern const char D_006C3FD0[]; /* "camera data" */
extern const char D_006C3FE0[]; /* "camera sw data" */
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_0036EDE8(void *);
void func_00115008(cameraKeeper *); /* sets the cameras and the tracks to their defaults */
}

cameraKeeper::cameraKeeper()
{
    for (s32 i = 0; i < CAMERAS; i++)
        tracks[i] = (CameraKey *)func_0036EDAC(D_006A59F8->frames * sizeof(CameraKey), D_006C3FD0, D_006C3FB0);
    switchData = (s8 *)func_0036EDAC(D_006A59F8->frames, D_006C3FE0, D_006C3FB0);
    func_00115008(this);
}

cameraKeeper::~cameraKeeper()
{
    for (s32 i = 0; i < CAMERAS; i++)
        func_0036EDE8(tracks[i]);
    func_0036EDE8(switchData);
}
