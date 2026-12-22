/* Points the global camera with the eye, target and roll stored in a view record, then updates it. */
/* matching device: the folder disables sibling calls; the retail function calls the update and returns itself. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

extern "C" {
struct Camera;
extern Camera *D_0064943C;
void func_002540E4(Camera *, u128 eye, u128 target, u128 down, f32 roll);
void func_00254280(Camera *);
}

/* matching device: use the fixed VU basis vector. */
register v4sf vz asm("vf0");

static inline v4sf Up()
{
    v4sf up;
    up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    return up;
}

static inline u128 NegativeUnitY()
{
    v4sf down;
    down = __builtin_mips5900_vsub(15, vz, vz, down);
    v4sf up = Up();
    down = __builtin_mips5900_vsub(15, down, up, down);
    return (u128)down;
}

/* Field names are inferred. */
struct View {
    u8 pad00[0x14];
    f32 roll;
    u8 pad18[8];
    u128 eye;
    u128 target;
};

extern "C" void func_0029C780(View *view)
{
    Camera *camera = D_0064943C;
    /* matching device: read the target before the eye. */
    u128 target = view->target;
    func_002540E4(camera, view->eye, target, NegativeUnitY(), view->roll);
    func_00254280(camera);
}
