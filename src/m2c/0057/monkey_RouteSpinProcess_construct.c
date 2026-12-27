#include "common.h"

typedef struct { s128 a, b; } Name;

/* The third entry supplies a numeric string after a 32-byte name. */
typedef struct {
    u8 pad[0x40];
    u8 *data;
    s32 count;
} Source;

typedef struct {
    void *table;
    s32 actor;
    u8 pad[8];
    Name name;
    f32 angle, time;
} Object;

f32 atoff(const char *);
extern f32 game_pictureTime;
extern u8 monkey_RouteSpinProcess_vtable[];
extern Name D_00708610;

/* Prepares turning around: reads the motion and the turns per second from the point; without them the monkey stands
 * still. */
void monkey_RouteSpinProcess_construct(Object *self, s32 actor, Source *src)
{
    s32 count = src->count;
    /* matching device: delay the actor store until the receiver has been saved. */
    __asm__("" : "+r"(actor));
    self->table = monkey_RouteSpinProcess_vtable;
    self->actor = actor;
    self->time = -1.0f;
    if (count == 3) {
        u8 *data = src->data;
        self->name.a = *(s128 *)(data + 0x20);
        self->name.b = *(s128 *)(data + 0x30);
        self->angle = 2.0f * (atoff((char *)data + 0x40) * 3.1415927f) * game_pictureTime;
    } else {
        self->angle = 0.0f;
        Name tmp = D_00708610;
        self->name.b = tmp.b;
        self->name.a = tmp.a;
    }
}
