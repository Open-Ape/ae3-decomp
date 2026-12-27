/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"
#include "game/entity/PersonalPhoneEntity.h"

typedef float Vec __attribute__((vector_size(16)));

/* Sound names are 32-byte buffers filled in place. */
struct Name { char text[32]; } __attribute__((aligned(16)));
/* matching device: retail holds this name twice; a type of its own gives the second use its own constant. */
struct NameAgain { char text[32]; } __attribute__((aligned(16)));
struct Talk { u8 pad[5]; bool busy; };

extern "C" {
extern const f32 game_pictureTime, D_006999E0, D_006999E4;
f32 EntityModel_getMotionTime(void *);
f32 EntityModel_getMotionLength(void *);
s32 EntityModel_isMotionFinished(void *);
void EntityModel_setMotionTime(void *, f32, f32);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
void stageCommand_beginModelEvent(void *);
Vec getPlayerPosition();
f32 Vector_dot(Vec, Vec);
}

static inline f32 distance(const PersonalPhoneEntity *self)
{
    Vec eye = getPlayerPosition();
    Vec d = __builtin_mips5900_vsub(15, eye, *(Vec *)&self->home, eye);
    return __builtin_sqrtf(Vector_dot(d, d));
}

/* Steps of the telephone from which the player calls: opens when the player is near, starts a call when hit, closes
 * when the player leaves. */
extern "C" void PersonalPhoneEntity_updateTransmitter(PersonalPhoneEntity *self)
{
    switch (self->f160) {
    case 1: {
        self->hit = false;
        f32 now = EntityModel_getMotionTime(self->model);
        f32 last = EntityModel_getMotionLength(self->model) - 0.5333333f;
        if (now >= last) {
            EntityModel_setMotionTime(self->model, last, 0.0f);
            self->f160 = 3;
        }
        break;
    }
    case 3:
        if (distance(self) < D_006999E4) {
            self->f160 = 17;
            Name name = {"COM3_NSYS_Keitai_Kaihei"};
            self->hit = false;
            sound_playAt(&name, self->position, 64, 64, 0, 0, 0, 1.0f);
            EntityModel_setMotionTime(self->model, EntityModel_getMotionTime(self->model), 1.0f);
        }
        break;
    case 2:
        if (distance(self) >= D_006999E4) {
            self->f160 = 8;
        } else if (self->hit) {
            /* matching device: read the frame time as a variable, so the reset stays behind it. */
            self->f4C4 = *(f32 *)&game_pictureTime * self->hitPower * -55.0f;
            self->f160 = 5;
            self->hitTime = 0.0f;
        }
        break;
    case 5:
        *(f32 *)&self->f52C = 0.0f;
        self->f160 = 6;
        break;
    case 6:
        self->hit = false;
        *(f32 *)&self->f52C += game_pictureTime;
        if (*(f32 *)&self->f52C > D_006999E0) {
            Name name = {"COM3_NSYS_Call2"};
            sound_playAt(&name, self->position, 64, 64, 0, 0, 0, 1.0f);
            stageCommand_beginModelEvent((u8 *)&self->f400);
            while (0) {} /* matching device: an empty statement keeps the stores apart from the call in scheduling. */
            self->f160 = 7;
            self->runsAlways = true;
        }
        break;
    case 7:
        if (!((Talk *)self->f490)->busy) {
            self->hit = false;
            self->f160 = 2;
        }
        break;
    case 8:
        EntityModel_setMotionTime(self->model, EntityModel_getMotionTime(self->model), -1.0f);
        self->f160 = 9;
        break;
    case 9: {
        f32 last = EntityModel_getMotionLength(self->model) - 0.5333333f;
        if (EntityModel_getMotionTime(self->model) <= last) {
            NameAgain name = {"COM3_NSYS_Keitai_Kaihei"};
            sound_playAt((const Name *)&name, self->position, 64, 64, 0, 0, 0, 1.0f);
            EntityModel_setMotionTime(self->model, last, 0.0f);
            self->hit = false;
            self->f160 = 3;
        }
        break;
    }
    case 17:
        if (EntityModel_isMotionFinished(self->model)) {
            self->f518 = 0;
            self->f160 = 2;
        }
        break;
    }
}
