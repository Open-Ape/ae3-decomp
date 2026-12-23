#include "common.h"

struct Settings { u8 pad[0x4C]; f32 rate; };
struct Game { u8 pad[0xF0]; Settings *settings; };
struct Sound {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x48];
    void *handle;
    u8 pad54[4];
    bool active;
    f32 x, y, z;
    u8 pad68[0x78];
    u8 *source;
    u8 padE4[0x30];
    s32 voiceLine;
    const char *soundName;
    s32 step;
};
struct Object {
    const char *vtable;
    u8 pad04[0x100];
    s32 count, limit;
    u8 pad10C[0x18];
    f32 initial;
    u8 pad128[0x1C];
    f32 low;
    s32 high;
    f32 scale;
    u8 *data;
    u8 pad154[0x20];
    s32 flag;
    u8 pad178[0xC];
    s32 f184, f188, f18C;
};

extern "C" {
extern const s128 D_0070E1B0;
extern Game *D_00697CF4;
extern u8 *D_006971D8;
extern const char D_006B2BC8[], D_0070E0E0[];
void func_0032593C(Object *, s128, void *);
void *func_00349604();

void func_00597074(Object *self, void *actor, u8 swing, u8 flag)
{
    Sound *sound = (Sound *)((u8 *)self + 0x40);
    func_0032593C(self, D_0070E1B0, actor);
    self->initial = 2.0f;
    self->f184 = 0;
    self->f188 = 0;
    self->vtable = D_006B2BC8;
    self->scale = D_00697CF4->settings->rate;
    self->data = D_006971D8 + 0xC0;
    self->f18C = 0;
    self->low = -1.0f;
    self->limit = 1;
    self->high = 0;
    self->count = 1;
    const char *name;
    if (swing) {
        name = 0;
    } else {
        name = D_0070E0E0;
        /* matching device: the barrier keeps the two arms as a branch. */
        asm volatile("");
    }
    sound->voiceLine = 3;
    sound->soundName = name;
    sound->handle = func_00349604();
    sound->x = 7.0f;
    sound->active = 0;
    sound->y = -1.0f;
    sound->z = 0.1f;
    sound->source = D_006971D8 + 0xF0;
    if (swing)
        sound->f04 = 1;
    else
        sound->step = 1;
    self->flag = flag != 0;
}
}
