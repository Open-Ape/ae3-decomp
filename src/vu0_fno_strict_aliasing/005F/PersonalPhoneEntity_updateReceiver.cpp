#include "common.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));

/* Sound names are 32-byte buffers filled in place. */
struct Name { char text[32]; } __attribute__((aligned(16)));
struct Pad { u8 pad0[0x20]; Vec left; u8 pad30[0x60]; Vec right; };
struct Speaker { u8 pad[5]; u8 busy; };
/* matching device: retail holds this name twice; a type of its own gives the second use its own constant. */
struct NameAgain { char text[32]; } __attribute__((aligned(16)));
struct Self {
    u8 pad[0x30];
    s128 pos;
    u8 pad40[0x10];
    bool called;
    u8 pad51[0xF];
    u8 message[0x8C];
    void *model;
    u8 padF0[0x70];
    s32 state;           /* 1 opening, 3 closed, 5-7 calling, 8-9 closing, 14-16 open */
    u8 pad164[4];
    bool pressed;
    u8 pad169[0x297];
    u8 path[0x90];
    Speaker *speaker;
    u8 pad494[0x30];
    f32 turn;
    u8 pad4C8[0x2C];
    f32 turnRate;
    f32 openTime;
    f32 idleTime;
    Vec lastPlayer;
    bool calling;
    bool watching;
    u8 pad512[0xA];
    f32 turnTime;
    u8 pad520[0xC];
    f32 callTime;
    s32 stillFrames;
    u8 pad534[0xC];
    Vec home;
};

extern "C" {
extern const f32 game_pictureTime, D_006999E0, D_006999E4, D_006999E8;
extern s32 pads_states;
extern Pad stickInputs;
extern s128 D_0071A2D0, D_0071A610;
f32 EntityModel_getMotionTime(void *);
f32 EntityModel_getMotionLength(void *);
s32 EntityModel_isMotionFinished(void *);
void EntityModel_setMotionTime(void *, f32, f32);
Vec getPlayerPosition();
f32 Vector_dot(Vec, Vec);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
void *getGameValues();
void Variables_setNumber(void *, void *, s32);
void personalPhone_keepGenieRunning(Self *);
void stageCommand_beginModelEvent(void *);
Entity *getPlayer();
s32 cameras_getCurrent();
s32 scopeCamera_find();
f32 cameras_getBlendTime();
}

static inline f32 distance(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vsub(15, a, b, a);
    return __builtin_sqrtf(Vector_dot(d, d));
}
static inline bool held(s32 mask) { return (pads_states & mask) != 0; }
/* matching device: returning the flag in a structure keeps the final byte mask. */
struct Flag { bool on; };
static inline Flag anyInput()
{
    Flag f;
    f.on = false;
    if (0.04f < Vector_dot(stickInputs.left, stickInputs.left)
        || 0.04f < Vector_dot(stickInputs.right, stickInputs.right)
        || held(0x200) || held(0x100) || held(0x40) || held(0x80))
        f.on = true;
    return f;
}
static inline s32 playerActive(Entity *actor)
{
    if (actor) {
        static const char key[16] __attribute__((aligned(16))) = "main_player";
        PlayerPart *part = (PlayerPart *)actor->query(*(const s128 *)key);
        if (part)
            return (u8)part->action();
    }
    return 0;
}

/* Steps of the telephone that calls the player: opens when he is near and starts the call when it is hit or he stands
 * still for a while. */
extern "C" void PersonalPhoneEntity_updateReceiver(Self *self)
{
    switch (self->state) {
    case 1: {
        self->pressed = false;
        f32 now = EntityModel_getMotionTime(self->model);
        f32 end = EntityModel_getMotionLength(self->model) - 0.5333333015f;
        if (now >= end) {
            f32 zero = 0.0f;
            EntityModel_setMotionTime(self->model, end, zero);
            self->openTime = zero;
            self->state = 3;
        }
        break;
    }
    case 3:
        if (distance(getPlayerPosition(), self->home) < D_006999E4) {
            self->state = 14;
            Name name = {"COM3_NSYS_Keitai_Kaihei"};
            self->pressed = false;
            sound_playAt(&name, self->pos, 64, 64, 0, 0, 0, 1.0f);
            EntityModel_setMotionTime(self->model, EntityModel_getMotionTime(self->model), 1.0f);
        }
        break;
    case 14:
        self->watching = true;
        if (EntityModel_isMotionFinished(self->model))
            self->state = 15;
        break;
    case 15:
        self->state = 16;
        self->idleTime = 0;
        self->lastPlayer = getPlayerPosition();
        self->stillFrames = 0;
    case 16: {
        self->watching = true;
        s32 idle = 1;
        Entity *player = getPlayer();
        if (player) {
            PlayerPart *part = (PlayerPart *)player->query(D_0071A2D0);
            if (part)
                idle = part->action() == 14;
            if (cameras_getCurrent() == scopeCamera_find())
                idle = 0;
            if (cameras_getBlendTime() != 0.0f)
                idle = 0;
            if (anyInput().on)
                idle = 0;
            if (playerActive(getPlayer()))
                idle = 0;
        } else {
            idle = 0;
        }
        if (idle == 1)
            self->stillFrames++;
        else
            self->stillFrames = 0;
        s32 still = 0;
        if (distance(getPlayerPosition(), self->lastPlayer) < 0.1f)
            still = 1;
        self->lastPlayer = getPlayerPosition();
        if (idle) {
            if (still && !self->calling)
                self->idleTime += game_pictureTime;
            else
                self->idleTime = 0;
        } else {
            self->idleTime = 0;
        }
        if ((self->idleTime > D_006999E8 && self->stillFrames >= 16) || self->pressed) {
            if (self->pressed) {
                /* matching device: read the frame time as a variable, so the reset stays behind it. */
                self->turn = *(f32 *)&game_pictureTime * self->turnRate * -55.0f;
                self->turnTime = 0;
            }
            self->state = 5;
        } else if (distance(getPlayerPosition(), self->home) > D_006999E4) {
            self->state = 8;
        }
        break;
    }
    case 8:
        EntityModel_setMotionTime(self->model, EntityModel_getMotionTime(self->model), -1.0f);
        self->state = 9;
    case 9: {
        f32 end = EntityModel_getMotionLength(self->model) - 0.5333333015f;
        if (EntityModel_getMotionTime(self->model) <= end) {
            NameAgain name = {"COM3_NSYS_Keitai_Kaihei"};
            sound_playAt((const Name *)&name, self->pos, 64, 64, 0, 0, 0, 1.0f);
            EntityModel_setMotionTime(self->model, end, 0.0f);
            self->state = 3;
        }
        break;
    }
    case 5:
        self->pressed = false;
        self->callTime = 0;
        self->calling = true;
        self->state = 6;
        break;
    case 6:
        self->pressed = false;
        self->callTime += game_pictureTime;
        if (self->callTime > D_006999E0) {
            Name name = {"COM3_NSYS_Call2"};
            sound_playAt(&name, self->pos, 64, 64, 0, 0, 0, 1.0f);
            self->state = 7;
            Variables_setNumber(getGameValues(), self->message, 1);
            personalPhone_keepGenieRunning(self);
            stageCommand_beginModelEvent(self->path);
            self->called = true;
        }
        break;
    case 7:
        if (!self->speaker->busy)
            self->state = 15;
        break;
    }
}
