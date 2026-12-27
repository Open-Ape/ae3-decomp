#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the state update, the seven effect parts and the timers. */
struct Part {
    u8 pad[0x68];
    s32 state, previous;
    s32 getState() const { return state; }
};
struct Model {
    u8 pad[0xA4];
    s32 fadeA4;
    u8 padA8[0x48];
    bool turning;
    u8 padF1[0x2C];
    bool moving;
    void setTurning(bool on) { turning = on; }
};
struct Motion {
    s128 direction, position;
    u8 pad20[0xE4];
    f32 speed, range;
};
struct Owner {
    u8 pad0[0x770];
    u8 fade[8];
    f32 fadeLimit;
    u8 pad77C[0x44];
    Motion motion;
    Model *model;
    u8 pad8D4[0x94];
    s32 state;
    u32 frames;
    s32 step;
    f32 time;
    u8 pad978[8];
    s64 serial;
    u8 pad988[8];
    bool flag990;
    u8 pad991[3];
    f32 delay;
    void *spark;
    u8 pad99C[0xB4];
    f32 deadTime;
    u8 padA54[0xC];
    Part parts[7];
};

extern "C" {
extern f32 game_pictureTime;
void VehicleEntity_robot_playMotion(Owner *, s32);
void RobotHud_setLocked(void *, u8);
void VehicleEntity_robot_playBoostSound(Owner *);
void RigidBody_addForceAt(Motion *, s128, s128);
void VehicleEntity_robot_playLanding02Sound(Owner *);
void VehicleEntity_robot_playBurnerSound(Owner *);
void VehicleEntity_robot_playPunchBeginSound(Owner *);
void VehicleEntity_robot_playBoostAttackSound(Owner *);
void VehicleEntity_robot_playPunchBlowSound(Owner *);
void effects_playFocusLines();
void VehicleExplosion_start(void *, s128, s128);
}

/* Moves a part to its next state, except a part already in the kept one. */
static inline void setPartUnless(Owner *self, s32 i, s32 kept, s32 next)
{
    if (self->parts[i].getState() != kept)
        self->parts[i].state = next;
}

/* matching device: pack the low pair first; the shared helper packs the high pair first. */
static inline s128 packVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Changes what the robot does (waiting, standing, jumping, punching, overheated, hit, destroyed) and starts the
 * motion, sound and jets for it. */
extern "C" void VehicleEntity_robot_setState(Owner *self, s32 state)
{
    s32 old = self->state;
    self->state = state;
    self->frames = 0;
    if (old == 11)
        self->flag990 = false;
    switch (state) {
    case 1:
        self->delay = game_pictureTime * 30.0f;
        VehicleEntity_robot_playMotion(self, 2);
        self->model->moving = true;
        self->model->setTurning(false);
        break;
    case 2:
        self->delay = game_pictureTime * 30.0f;
        self->model->moving = true;
        break;
    case 3:
        self->model->setTurning(true);
        if (old >= 5 && old <= 7)
            RobotHud_setLocked(self->spark, 0);
        else if (old == 1)
            VehicleEntity_robot_playMotion(self, 1);
        setPartUnless(self, 0, 1, 2);
        setPartUnless(self, 5, 1, 2);
        setPartUnless(self, 6, 1, 2);
        setPartUnless(self, 1, 1, 0);
        setPartUnless(self, 2, 1, 0);
        setPartUnless(self, 3, 1, 0);
        setPartUnless(self, 4, 1, 0);
        VehicleEntity_robot_playBoostSound(self);
        break;
    case 4:
        RigidBody_addForceAt(&self->motion, m2c_ee_vec4_bits(0.0f, 2000.0f, 0.0f, 0.0f), self->motion.position);
        self->time = 0.0f;
        VehicleEntity_robot_playMotion(self, 10);
        self->model->setTurning(false);
        setPartUnless(self, 0, 1, 3);
        setPartUnless(self, 5, 1, 3);
        setPartUnless(self, 6, 1, 3);
        VehicleEntity_robot_playLanding02Sound(self);
        VehicleEntity_robot_playBurnerSound(self);
        break;
    case 5:
        VehicleEntity_robot_playMotion(self, 11);
        self->serial++;
        self->model->setTurning(false);
        VehicleEntity_robot_playPunchBeginSound(self);
        break;
    case 6:
        VehicleEntity_robot_playMotion(self, 13);
        self->serial++;
        self->model->setTurning(false);
        VehicleEntity_robot_playPunchBeginSound(self);
        break;
    case 7:
        VehicleEntity_robot_playMotion(self, 15);
        self->serial++;
        self->model->setTurning(false);
        setPartUnless(self, 0, 1, 3);
        setPartUnless(self, 5, 1, 3);
        setPartUnless(self, 6, 1, 3);
        VehicleEntity_robot_playBoostAttackSound(self);
        VehicleEntity_robot_playPunchBlowSound(self);
        effects_playFocusLines();
        break;
    case 8:
        VehicleEntity_robot_playMotion(self, 17);
        self->serial++;
        self->model->setTurning(false);
        VehicleEntity_robot_playPunchBeginSound(self);
        break;
    case 9:
        VehicleEntity_robot_playMotion(self, 16);
        self->serial++;
        self->model->setTurning(false);
        VehicleEntity_robot_playPunchBeginSound(self);
        break;
    case 10:
        break;
    case 11:
        self->flag990 = true;
        VehicleEntity_robot_playMotion(self, 18);
        for (s32 i = 0; i < 7; i++)
            setPartUnless(self, i, 1, 0);
        break;
    case 12:
        RigidBody_addForceAt(&self->motion, m2c_ee_vec4_bits(0.0f, 500.0f, 0.0f, 0.0f), self->motion.position);
        VehicleEntity_robot_playMotion(self, 3);
        for (s32 i = 0; i < 7; i++)
            setPartUnless(self, i, 1, 2);
        break;
    case 13:
        VehicleEntity_robot_playMotion(self, 0);
        VehicleExplosion_start(self->fade, self->motion.position, packVec4(10.0f, 10.0f, 10.0f, 0.0f));
        self->fadeLimit = 2.0f;
        self->model->fadeA4 = 0;
        self->deadTime = 0.0f;
        break;
    }
    self->step = 0;
}
