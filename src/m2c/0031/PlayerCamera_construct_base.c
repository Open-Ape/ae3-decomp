#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerCamera_reset(void *, M2C_UNK);
M2C_UNK PlayerCameraBase_construct();
extern M2C_UNK PlayerCamera_vtable;
extern M2C_UNK PlayerCameraInterface_vtable;

/* Constructor for derived classes: clears the tracks for turning and shifting and sets the camera behind its target
 * with the normal settings. */
void PlayerCamera_construct_base(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    PlayerCameraBase_construct(arg0, arg1, arg2, arg3);
    M2C_FIELD(arg0, s32 *, 0x428) = 0;
    M2C_FIELD(arg0, void **, 0x42C) = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerCamera_vtable;
    M2C_FIELD(arg0, s32 *, 0x430) = 0;
    M2C_FIELD(arg0, s32 *, 0x434) = 0;
    M2C_FIELD(arg0, s32 *, 0x438) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x424) = &PlayerCameraInterface_vtable;
    M2C_FIELD(arg0, s32 *, 0x43C) = 0;
    M2C_FIELD(arg0, s32 *, 0x440) = 0;
    M2C_FIELD(arg0, s32 *, 0x444) = 0;
    M2C_FIELD(arg0, s32 *, 0x448) = 0;
    M2C_FIELD(arg0, s32 *, 0x44C) = 0;
    M2C_FIELD(arg0, s32 *, 0x450) = 0;
    M2C_FIELD(arg0, s32 *, 0x454) = 0;
    M2C_FIELD(arg0, s32 *, 0x458) = 0;
    M2C_FIELD(arg0, s32 *, 0x45C) = 0;
    M2C_FIELD(arg0, s32 *, 0x460) = 0;
    M2C_FIELD(arg0, s32 *, 0x464) = 0;
    M2C_FIELD(arg0, s32 *, 0x468) = 0;
    M2C_FIELD(arg0, s32 *, 0x46C) = 0;
    M2C_FIELD(arg0, s32 *, 0x470) = 0;
    M2C_FIELD(arg0, s32 *, 0x474) = 0;
    M2C_FIELD(arg0, s32 *, 0x478) = 0;
    M2C_FIELD(arg0, s32 *, 0x47C) = 0;
    M2C_FIELD(arg0, s32 *, 0x480) = 0;
    M2C_FIELD(arg0, s32 *, 0x484) = 0;
    M2C_FIELD(arg0, s32 *, 0x488) = 0;
    M2C_FIELD(arg0, s32 *, 0x48C) = 0;
    M2C_FIELD(arg0, s32 *, 0x490) = 0;
    M2C_FIELD(arg0, s32 *, 0x494) = 0;
    M2C_FIELD(arg0, s32 *, 0x498) = 0;
    M2C_FIELD(arg0, s32 *, 0x49C) = 0;
    M2C_FIELD(arg0, s32 *, 0x4A0) = 0;
    M2C_FIELD(arg0, s32 *, 0x4A4) = 0;
    M2C_FIELD(arg0, s32 *, 0x4A8) = 0;
    M2C_FIELD(arg0, f32 *, 0x4E4) = 1.0f;
    M2C_FIELD(arg0, s32 *, 0x4AC) = 0;
    M2C_FIELD(arg0, s32 *, 0x4B0) = 0;
    M2C_FIELD(arg0, f32 *, 0x4F0) = 55.0f;
    M2C_FIELD(arg0, s32 *, 0x4B4) = 0;
    M2C_FIELD(arg0, s32 *, 0x4B8) = 0;
    M2C_FIELD(arg0, s32 *, 0x4BC) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C0) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C4) = 0;
    M2C_FIELD(arg0, s8 *, 0x4C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x4CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x4D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x4D4) = 0;
    M2C_FIELD(arg0, s8 *, 0x4D9) = 0;
    M2C_FIELD(arg0, s32 *, 0x4DC) = 0;
    M2C_FIELD(arg0, s32 *, 0x4E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x4E8) = 0;
    M2C_FIELD(arg0, s8 *, 0x4EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x4F4) = 0;
    PlayerCamera_reset(arg0, 1);
}
