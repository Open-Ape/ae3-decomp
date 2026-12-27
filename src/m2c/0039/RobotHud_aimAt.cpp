#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: extract one floating lane with the EE word shift. */
static inline f32 First(s128 v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* Layout inferred from the input check, timer and frame count. */
struct Object {
    void *owner;
    u8 active;
    f32 timer;
    s32 frames;
    u8 updated;
    s128 position, target;
};
extern "C" {
extern f32 game_pictureTime;
extern void *D_0064943C;
s128 SceneCamera_toScreen(void *, s128);
void RobotHud_setLocked(Object *, s32);
s32 VehicleEntity_robot_keepsTargetLock(void *);
void VehicleEntity_robot_playLockOnBeginSound(void *);
void VehicleEntity_robot_playLockOnSound(void *);

/* Follows the target point on the screen: half a second inside the sight locks on to it, outside the lock is lost
 * except during a punch. */
void RobotHud_aimAt(Object *p, s128 target)
{
    void *input = D_0064943C;
    p->target = target;
    p->updated = 1;
    s128 pos = SceneCamera_toScreen(input, target);
    p->position = pos;
    f32 x = First(pos);
    f32 y = First((s128)__builtin_mips5900_prot3w((v4si)pos));
    bool inside = x > -0.5f && x < 0.5f && y > -0.8f && y < 0.0f;
    if (inside) {
        if (!p->active) {
            p->timer -= game_pictureTime;
            if (!p->frames)
                VehicleEntity_robot_playLockOnBeginSound(p->owner);
            ++p->frames;
            if (p->timer < 0.0f) {
                RobotHud_setLocked(p, 1);
                VehicleEntity_robot_playLockOnSound(p->owner);
            }
        }
    } else if (!VehicleEntity_robot_keepsTargetLock(p->owner)) {
        RobotHud_setLocked(p, 0);
    }
}
}
