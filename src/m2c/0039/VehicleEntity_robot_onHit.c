#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
#include "game/vehicles/VehicleEntity_robot.h"

typedef struct { s128 part[2]; } Name;
void *effects_playScaled(void *, s128 *, s128, s128);
void vibration_play(s32, s32, f32, f32);
void Octaword_fromText(Name *, void *);
s32 sound_play(Name *);
s32 VehicleEntity_robot_setState(void *, s32);
s32 VehicleEntity_recordHit(void *, s32, s32, void *);
f32 VehicleEntity_getHpFactor(void *);
void VehicleFlash_start(void *, s32, f32, f32);
extern Name D_0071F170;
extern char D_0071F190[], D_0071F1A0[];

/* Called when something hits the robot: takes health, flashes, vibrates and lets it stagger unless it is attacking;
 * answers 2 while nobody drives it. */
s32 VehicleEntity_robot_onHit(VehicleEntity_robot *self, s32 arg1, s32 arg2, void *event) {
    Name name;
    s128 result;
    s32 ok = VehicleEntity_recordHit(self, arg1, arg2, event);
    if (ok) {
        if (self->active != 0) {
            f32 delta = -M2C_FIELD(event, f32 *, 0x20);
            f32 scale = VehicleEntity_getHpFactor(self);
            f32 max = self->maximum;
            f32 value = self->health + delta * scale;
            self->health = value;
            if (max < value) {
                self->health = max;
                /* matching device: keep the conditional store separate from the initial update. */
                __asm__ volatile("" ::: "memory");
            }
            VehicleFlash_start(self->shake, 2, 0.4f, 1.0f);
            name = D_0071F170;
            vibration_play(0, (s32)&name, 1.0f, 1.0f);
            /* matching device: finish using the copied name before reusing its storage. */
            __asm__ volatile("" ::: "memory");
            Octaword_fromText(&name, D_0071F190);
            sound_play(&name);
            Octaword_fromText(&name, D_0071F1A0);
            s128 point = M2C_FIELD(event, s128 *, 0x10);
            /* matching device: hold the bits of 2.0f in t7 for both pairs. */
            register s32 two asm("t7") = 0x40000000;
            /* matching device: pack the two low lanes before setting up the high pair. */
            s128 low = m2c_ee_ppacw_bits(two, two);
            /* matching device: finish the lower pair before setting up the output pointer. */
            __asm__ volatile("" ::: "memory");
            /* matching device: keep a separate zero lane in t6. */
            register s32 zero asm("t6") = 0;
            /* matching device: build the upper lanes directly in the fourth argument. */
            register s128 high asm("a3");
            /* matching device: combine the zero lane with 2.0f before the final pack. */
            __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(zero), "r"(two));
            effects_playScaled(&result, name.part, point, m2c_ee_ppacw_bits(high, low));
            if ((u32)(self->unknown_968 - 5) >= 6U) {
                VehicleEntity_robot_setState(self, 12);
            }
        } else {
            return 2;
        }
    }
    return ok != 0;
}
