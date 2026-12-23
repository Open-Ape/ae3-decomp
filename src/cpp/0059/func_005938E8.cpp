#include "common.h"
#include "voice_line.h"

struct Settings {
    u8 pad[0x4C];
    f32 first, second, third;
};
struct Manager {
    u8 pad[0xF0];
    Settings *settings;
};
struct Source {
    u8 pad[4];
    s32 id;
};
struct Object {
    const char *vtable;
    u8 pad04[0x8C];
    void *handle;
    u8 pad94[4];
    bool active;
    f32 x, y, z;
    u8 padA8[0x5C];
    s32 count, limit;
    u8 pad10C[0x18];
    f32 initial;
    u8 pad128[0x1C];
    f32 low, high, scale;
    u8 *data;
    s32 voiceLine;
    const char *soundName;
    s32 step;
    u8 pad160[8];
    Source *source;
    s32 state;
    u8 pad170[8];
    f32 first, second, third;
    u8 pad184[0x1C];
    volatile f32 value;
    s32 slots[6];
    bool enabled;
    s32 flags;
};

extern "C" {
void func_0032593C(Object *, s128, s32);
void *func_00349604();
extern u8 *D_00697178;
extern Manager *D_00697CF4;
extern const char D_006B29B8[];
extern s128 D_0070D1C0;

void func_005938E8(Object *self, Source *source)
{
    Settings *settings = D_00697CF4->settings;
    f32 second = settings->second;
    f32 first = settings->first;
    f32 third = settings->third;
    func_0032593C(self, D_0070D1C0, source->id);

    /* matching device: volatile keeps the reload between clearing value and copying it. */
    self->value = 0.0f;
    self->source = source;
    self->initial = self->value;
    self->vtable = D_006B29B8;
    self->second = second;
    self->third = third;
    self->first = first;
    self->limit = 0x63;
    self->low = 9.0f;
    self->count = 0x63;
    self->scale = first;
    self->high = 29.0f;
    self->voiceLine = VOICE_LINE(44);
    self->data = D_00697178 + 0x80;
    self->state = 0;
    self->slots[0] = 0;
    self->slots[1] = 0;
    self->slots[2] = 0;
    self->slots[3] = 0;
    self->slots[4] = 0;
    self->slots[5] = 0;
    self->enabled = false;
    self->flags = 0;
    self->soundName = 0;
    self->handle = func_00349604();
    self->step = 1;
    self->x = 13.0f;
    self->y = -1.0f;
    self->z = 0.11f;
    self->active = false;
}
}
