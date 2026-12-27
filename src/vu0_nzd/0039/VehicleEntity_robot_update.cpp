#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 keeps the target offset in the VU. */
typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the update calls, the seven effect parts and the timers. */
struct Matrix;
extern "C" void Matrix_construct(Matrix *);
struct Matrix {
    s128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
};
struct Name { s128 lo, hi; };
struct Part {
    u8 pad[0x68];
    s32 state, previous;
};
struct Target {
    struct VTable {
        u8 pad[12];
        s32 (*lookup)(Target *, s128, Matrix *);
    } *vt;
    u8 pad4[0x2C];
    Vec position;
};
struct Spark { u8 pad[0x40]; f32 distance; };
struct Model {
    u8 pad[0xA2];
    bool active;
    u8 padA3[9];
    bool shaking;
};
struct Params {
    u8 pad0[0x20];
    bool raised;
    u8 pad21[7];
    bool tracked, placed;
    s128 position;
    u8 pad40[0x400];
};
struct Motion {
    Vec direction, position;
    u8 pad20[0xE4];
    f32 speed, range;
};
struct VehicleEntity_robot {
    u8 pad0[0x60];
    f32 health, maximum;
    u8 pad68[0x2A8];
    u8 params[0x444];
    u8 shake[0x1C];
    u8 fade[0x10];
    s128 fadePosition;
    u8 pad790[0x10];
    u8 blink[0x20];
    Motion motion;
    Model *model;
    bool active;
    u8 pad8D5[0xB];
    u8 first[0x40], second[0x40];
    void *camera;
    f32 field964;
    s32 state;
    u32 frames;
    u8 pad970[0x18];
    f32 charge;
    u8 pad98C[0xC];
    Spark *spark;
    u8 pad99C[4];
    Target *target;
    u8 pad9A4[0xAC];
    f32 deadTime;
    s32 countdown;
    u8 padA58[8];
    Part parts[7];
};

extern "C" {
extern f32 game_pictureTime;
extern const Name D_0071F260;
extern const s128 D_0071F280;
void vehicleMarker_updateDelay(VehicleEntity_robot *);
void VehicleFlash_update(void *, f32);
void VehicleExplosion_update(void *, f32);
void VehicleWarpIn_update(void *, f32);
void VehicleEntity_updateDamageFlash(VehicleEntity_robot *);
void RigidBody_clearForces(Motion *);
void RigidBody_getMatrix(Motion *, void *);
void VehicleEntity_robot_drive(VehicleEntity_robot *, f32);
void VehicleEntity_robot_collide(VehicleEntity_robot *);
void VehicleEntity_robot_straightenUp(VehicleEntity_robot *);
void RigidBody_updateVelocities(Motion *, f32);
void RigidBody_move(Motion *, f32);
void VehicleEntity_robot_updateStartDelay(VehicleEntity_robot *);
void cameras_changeByName(const Name &, s32, f32);
f32 VehicleEntity_getSpeedFactor(VehicleEntity_robot *);
f32 vehicle_speedFromKmh(f32);
s32 EntityHandle_isValid(Target **);
void RobotHud_aimAt(Spark *, s128);
f32 Vector_dot(Vec, Vec);
void VehicleEntity_robot_playBoostAlarmSound(VehicleEntity_robot *);
void screenGhost_start(f32, f32);
void Puppet_update(Model *);
f32 VehicleExplosion_getOpacity(void *);
void Puppet_setContext(Model *, s32);
void Puppet_setTint(Model *, s128, f32);
s32 VehicleExplosion_isActive(void *);
void VehicleEntitySettings_constructCopy(Params *, const void *);
Target *getPlayer();
void VehicleEntity_robot_create(Params *);
void Entity_kill(VehicleEntity_robot *);
void Puppet_show(Model *, s32);
void VehicleEntity_robot_setState(VehicleEntity_robot *, s32);
s32 VehicleWarpIn_isActive(void *);
void Puppet_clearContext(Model *);
void Puppet_clearTint(Model *);
void Puppet_clearFog(Model *);
f32 VehicleWarpIn_getOpacity(void *);
}

static inline f32 length(Vec v) { return __builtin_sqrtf(Vector_dot(v, v)); }

static inline s128 colour(f32 r, f32 g, f32 b, f32 a)
{
    s128 rg = m2c_ee_ppacw_bits(g, r);
    s128 ba = m2c_ee_ppacw_bits(a, b);
    return m2c_ee_ppacw(ba, rg);
}

/* Runs the robot for one frame: driving, collision, target, damage of the jets, and its destruction and return after 3
 * seconds. */
extern "C" void VehicleEntity_robot_update(VehicleEntity_robot *self)
{
    vehicleMarker_updateDelay(self);
    f32 dt = game_pictureTime;
    VehicleFlash_update(self->shake, dt);
    VehicleExplosion_update(self->fade, dt);
    VehicleWarpIn_update(self->blink, dt);
    VehicleEntity_updateDamageFlash(self);
    RigidBody_clearForces(&self->motion);
    RigidBody_getMatrix(&self->motion, self->first);
    VehicleEntity_robot_drive(self, dt);
    VehicleEntity_robot_collide(self);
    if (self->state < 4)
        VehicleEntity_robot_straightenUp(self);
    RigidBody_updateVelocities(&self->motion, dt);
    RigidBody_move(&self->motion, dt);
    VehicleEntity_robot_updateStartDelay(self);

    if (self->active) {
        if (self->countdown > 0 && --self->countdown == 0) {
            Name name = D_0071F260;
            cameras_changeByName(name, 0, 1.0f);
        }
        self->motion.speed = vehicle_speedFromKmh(VehicleEntity_getSpeedFactor(self) * 150.1f);
        if (EntityHandle_isValid(&self->target)) {
            Target *target = self->target;
            Matrix m;
            if ((u8)target->vt->lookup(target, D_0071F280, &m)) {
                RobotHud_aimAt(self->spark, m.w);
                self->spark->distance =
                    length(__builtin_mips5900_vsub(15, target->position, self->motion.position, target->position)) * 10.0f;
            }
        }
        if (self->charge * 0.5f > 0.4f && !(self->frames % 30))
            VehicleEntity_robot_playBoostAlarmSound(self);
        if (self->state == 7 && self->frames % 20 == 19)
            screenGhost_start(0.7f, 0.8f);
        f32 ratio = self->health / self->maximum;
        if (ratio < 0.7f) {
            if (self->parts[2].state != 1)
                self->parts[2].state = 1;
            if (ratio < 0.5f) {
                if (self->parts[3].state != 1)
                    self->parts[3].state = 1;
                if (ratio < 0.2f) {
                    if (self->parts[6].state != 1)
                        self->parts[6].state = 1;
                    if (self->parts[1].state != 1)
                        self->parts[1].state = 1;
                }
            }
        }
    }

    Puppet_update(self->model);
    if (!self->active) {
        if (self->health <= 0.0f) {
            if (self->state == 13) {
                self->fadePosition = (s128)self->motion.position;
                f32 amount = VehicleExplosion_getOpacity(self->fade);
                Puppet_setContext(self->model, 11);
                Puppet_setTint(self->model, colour(0.5f, 0.5f, 0.5f, amount), 1.0f - amount);
                if (!VehicleExplosion_isActive(self->fade)) {
                    self->deadTime += game_pictureTime;
                    if (self->deadTime > 3.0f) {
                        Params params;
                        VehicleEntitySettings_constructCopy(&params, self->params);
                        params.raised = true;
                        if (params.tracked) {
                            params.placed = true;
                            params.position = (s128)getPlayer()->position;
                        }
                        VehicleEntity_robot_create(&params);
                        Entity_kill(self);
                    } else {
                        Puppet_show(self->model, 0);
                        Model *model = self->model;
                        model->shaking = false;
                        model->active = false;
                    }
                }
            } else {
                VehicleEntity_robot_setState(self, 13);
            }
        } else if (self->state == 0) {
            if (!VehicleWarpIn_isActive(self->blink)) {
                VehicleEntity_robot_setState(self, 1);
                Puppet_clearContext(self->model);
                Puppet_clearTint(self->model);
                Puppet_clearFog(self->model);
            } else {
                f32 amount = VehicleWarpIn_getOpacity(self->blink);
                Puppet_setContext(self->model, 11);
                Puppet_setTint(self->model, colour(0.5f, 0.5f, 0.5f, amount), 1.0f - amount);
            }
        }
    }
    self->frames++;
}
