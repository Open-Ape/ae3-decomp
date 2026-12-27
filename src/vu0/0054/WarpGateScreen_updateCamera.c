#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
#include "game/tables/WarpGateScreen.h"

typedef float v4sf __attribute__((vector_size(16)));
extern s32 warpGate_isEntering;
extern f32 warpGate_cameraForward, warpGate_cameraUp;

void cameras_changeByName(void *, s32, f32);
s32 cameras_change(s32, s32, f32);
int playerCamera_find(void);

/* matching device: inline both packed coordinate pairs so the VU addition can overlap the stores. */
static inline __attribute__((always_inline)) void set_view(void *self, f32 y, f32 z) {
    s128 xy = m2c_ee_ppacw_bits(y, 0.0f);
    s128 zw = m2c_ee_ppacw_bits(0.0f, z);
    s128 origin = m2c_ee_ppacw(zw, xy);
    s128 offsetXY = m2c_ee_ppacw_bits(10.0f, 0.0f);
    s128 offsetZW = m2c_ee_ppacw_bits(0.0f, -500.0f);
    s128 offset = m2c_ee_ppacw(offsetZW, offsetXY);
    void *camera = M2C_FIELD(self, void **, 0xC);
    v4sf end = __builtin_mips5900_vadd(15, (v4sf)origin, (v4sf)offset, (v4sf)origin);
    M2C_FIELD(camera, v4sf *, 0x40) = end;
    M2C_FIELD(camera, s128 *, 0x30) = origin;
}

/* Every frame after the approach scene: switches to the gate camera, moves it into the gate when a stage is entered,
 * and returns to the player camera. */
void WarpGateScreen_updateCamera(WarpGateScreen *self) {
    if (!self->unknown_10) {
        if (self->enabled) {
            self->unknown_10 = 1;
            cameras_changeByName(&self->unknown_20, 0, 1.0f);
            /* matching device: keep the activation call on the shared return path. */
            __asm__ volatile ("" ::: "memory");
        }
    } else if (!warpGate_isEntering) {
        _Bool active = self->enabled;
        set_view(self, 71.4f, -240.0f);
        if (!active) {
            cameras_change(playerCamera_find(), 0, 0.5f);
            self->unknown_10 = 0;
        }
    } else {
        _Bool active = self->enabled;
        set_view(self, warpGate_cameraUp * 0.125f + 71.4f, -240.0f - warpGate_cameraForward * 1.6f);
        if (!active) {
            cameras_change(playerCamera_find(), 0, 1.0f);
            self->unknown_10 = 0;
        }
    }
}
