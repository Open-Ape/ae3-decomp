#include "m2c_ee_packed.h"

/* Layout inferred from the 160-byte copy and the handle, count and timer accesses. */
struct Motion { s128 data[10]; };
struct Handle {
    u8 pad[0x30];
    u8 active;
};
struct Object {
    Motion motion;
    s32 id;
    Handle *handle;
    s32 count;
    f32 timer;
};

extern "C" {
extern f32 game_pictureTime;
void SoftTriangle_addVelocity(Motion *, s128);
void SoftTriangle_move(Motion *);
void SoftTriangle_keepShape(Motion *);
s32 SoftTriangle_collide(Motion *, Motion *, s32, s32, s32);
void SoftTriangle_follow(Motion *, Motion *);
}

extern "C" void enemy_MonkeyRobotCartridge_releaseModel(Object *);

/* Applies gravity and collision response to a live casing and removes it after four collisions or when its lifetime
 * runs out. */
extern "C" void enemy_MonkeyRobotCartridge_update(Object *obj)
{
    if (!obj->handle)
        return;
    f32 drop = game_pictureTime * 196.0f * 0.02f;
    Motion next = obj->motion;
    /* matching device: pack the four scalar lanes with the EE vector helper. */
    SoftTriangle_addVelocity(&next, m2c_ee_vec4_bits(0.0f, -drop, 0.0f, 1.0f));
    SoftTriangle_move(&next);
    SoftTriangle_keepShape(&next);
    if (SoftTriangle_collide(&next, &obj->motion, 1, 0, 0) && ++obj->count >= 4) {
        enemy_MonkeyRobotCartridge_releaseModel(obj);
        return;
    }
    SoftTriangle_follow(&obj->motion, &next);
    obj->timer -= game_pictureTime;
    if (obj->timer < 0.0f) {
        enemy_MonkeyRobotCartridge_releaseModel(obj);
    }
}
