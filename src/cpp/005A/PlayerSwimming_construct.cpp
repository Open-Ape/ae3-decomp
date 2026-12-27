#include "common.h"

/* Layouts inferred from the constructor's stores. Field names are guesses. */
struct Handle {
    s16 index, serial;
    Handle() : index(-1), serial(-1) {}
};
struct Key { char text[16]; } __attribute__((aligned(16)));
struct Trails { Handle handles[2]; };
struct Point {
    s128 value;
    Point() {}
};
struct Points { Point points[2]; };
struct Actor {
    u8 pad[0x84C];
    s32 mode;
    bool active;
};
struct Owner {
    u8 pad[4];
    Actor *actor;
    u8 gap[0x38 - 8];
    f32 speed;
};
/* The third argument arrives as one byte and is copied without a test. */
struct Flag { bool on; };
struct Action {
    const char *table;
    Key key;
    Actor *actor;
    s32 field24;
    bool flag28, flag29, flag2A;
    Owner *owner;
    s32 (Action::*step)();
    s32 field38;
    bool ready;
    Flag kind;
    bool flag3E, flag3F, flag40;
    s32 field44, field48;
    f32 field4C;
    s32 timer;
    f32 field54, field58, field5C, field60, field64, field68, field6C;
    s32 idle;
    f32 field74, field78, field7C, field80, field84, field88, field8C, field90, field94, field98, field9C,
        fieldA0, fieldA4, fieldA8;
    u8 padAC[0xBC - 0xAC];
    Handle effect, splash;
    Trails trails;
    Points points;
    const char *listener;

    s32 Step() __asm__("PlayerSwimming_begin");
};

inline void *operator new(unsigned int, void *p) { return p; }

extern "C" {
void cameras_shake(f32, f32, f32, f32);
void CameraRequest_construct_base(void *, s32);
extern Key D_0070F6B0;
extern const char PlayerSwimming_vtable[], PlayerSwimmingCamera_vtable[];
}

/* Prepares the swimming camera and effects, records whether to start underwater and preserves the current air supply
 * when the supplied value is negative. */
extern "C" void PlayerSwimming_construct(Action *self, Owner *source, Flag type, f32 speed)
{
    self->key = D_0070F6B0;
    self->actor = source->actor;
    self->field24 = 0;
    self->flag28 = false;
    self->flag29 = false;
    self->flag2A = false;
    self->owner = source;
    self->table = PlayerSwimming_vtable;
    self->step = &Action::Step;
    self->kind = type;
    self->field38 = 0;
    self->ready = false;
    self->flag40 = false;
    self->field44 = 0;
    self->field48 = 0;
    self->field4C = 0;
    self->timer = 0;
    self->field54 = 0;
    self->field58 = 0;
    self->field5C = 0;
    self->field60 = 0;
    self->field64 = 0;
    self->field68 = 0;
    self->field6C = 0;
    self->field74 = 0;
    self->field78 = 0;
    self->field7C = 0;
    self->field80 = 0;
    self->field84 = 0;
    self->field88 = 0;
    self->field8C = 0;
    self->field90 = 0;
    self->field94 = 0;
    self->field98 = 0;
    self->field9C = 0;
    self->fieldA0 = 0;
    self->fieldA4 = 0;
    self->fieldA8 = 0;
    self->effect.index = -1;
    self->effect.serial = -1;
    self->splash.index = -1;
    self->splash.serial = -1;
    new (&self->trails) Trails;
    new (&self->points) Points;
    CameraRequest_construct_base(&self->listener, 101);
    self->listener = PlayerSwimmingCamera_vtable;
    if (speed >= 0.0f)
        self->owner->speed = speed;
    if (self->actor->active) {
        self->ready = true;
    } else if (self->actor->mode == 6) {
        cameras_shake(-0.3f, 3.0f, 0.6f, 0.0f);
        self->ready = true;
    }
}

