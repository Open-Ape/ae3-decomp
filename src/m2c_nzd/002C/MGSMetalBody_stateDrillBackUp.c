#include "common.h"

/* Sinks an object to its lowest height while playing one of three effects now and then,
   and then waits a second before the next state. Field names are inferred. */

typedef struct {
    s32 word[8];
} Name;

typedef struct {
    const char *name[3];
} Names;

typedef struct {
    s128 position;
    u8 pad10[0x1E8];
    s64 serial;
    u8 pad200[0x28];
    f32 height;
    f32 unk22C;
    u8 pad230[4];
    s32 unk234;
    u8 pad238[4];
    f32 wait;
    u8 pad240[0x48];
    s32 state;
    u8 pad28C[0xC];
    f32 timer;
} Self;

extern f32 game_pictureTime;
extern s64 D_006A2F28;
extern u8 gameRandom[];
extern const Names D_006FB110;
void MGSMetalBody_cameraLevel(Self *);
void MGSMetalBody_shakeRandomly(Self *, u32, f32);
void Octaword_fromText(Name *, const char *);
s32 sound_playAt(Name *, s128, s32, s32, s32, s32, s32, f32);
u32 Random_next(void *);

/* Drives the robot back a little to gather speed for the drill attack. */
void MGSMetalBody_stateDrillBackUp(Self *self) {
    MGSMetalBody_shakeRandomly(self, 0x03030303, 0.5f);
    MGSMetalBody_cameraLevel(self);
    self->unk234 = 0;
    if (self->height > -12.5f) {
        self->height -= 0.16f;
        self->timer += game_pictureTime;
        if (self->timer >= 0.5f) {
            Names names = D_006FB110;
            Name name;
            u32 pick = (Random_next(gameRandom) >> 16) % 3;

            self->timer -= 0.5f;
            Octaword_fromText(&name, names.name[pick]);
            sound_playAt(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
        }
        if (self->height < -12.5f) self->height = -12.5f;
    } else {
        self->wait += game_pictureTime;
        if (self->wait > 1.0f) {
            s64 next, serial;

            self->wait = 0.0f;
            self->state = 0x22;
            next = D_006A2F28;
            /* matching device: copy the serial number only after the state is stored. */
            __asm__("" : "=r"(serial) : "0"(next), "m"(self->state));
            self->timer = 0.0f;
            self->unk22C = 0.2f;
            next++;
            D_006A2F28 = next;
            self->serial = serial;
        }
    }
}
