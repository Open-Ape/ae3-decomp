/* matching device: -fforce-addr preserves the retail instruction order. */
#include "common.h"

typedef struct UiGroup UiGroup;
typedef struct {
    UiGroup *group;
    f32 speed, time;
    s8 index[4];
    s32 count;
    u8 updated, visible;
    f32 size;
} Panel;

typedef struct {
    u8 pad[0x6C];
    s32 modes[4];
    s32 current;
} State;

extern State D_00649910;
extern void func_0038D9CC(UiGroup *, s32);
extern void func_0038EFC8(UiGroup *, f32);
extern void func_0038F5D4(UiGroup *, s32, f32);
extern void func_0038F858(UiGroup *, f32, f32, f32);
extern void func_0038F8EC(UiGroup *, s32, f32, f32, f32);

void func_002AFF64(Panel *self)
{
    State *state = &D_00649910;
    if (state->modes[state->current] == 5 && self->visible) {
        f32 scale = 0.3f;
        f32 frame;
        f32 size;
        func_0038D9CC(self->group, 8);
        func_0038EFC8(self->group, self->time * self->speed);
        size = self->size * scale;
        func_0038F858(self->group, self->time * self->speed, size, size);
        func_0038F8EC(self->group, self->index[0], self->time * self->speed, scale, scale);
        func_0038F8EC(self->group, self->index[1], self->time * self->speed, scale, scale);
        func_0038F8EC(self->group, self->index[2], self->time * self->speed, scale, scale);
        func_0038F8EC(self->group, self->index[3], self->time * self->speed, scale, scale);
        int visible = self->time >= 0.8f;
        int few = self->count < 5;
        if (visible & few) {
            frame = 1.0f;
            /* matching device: separate adjacent operations. */
            __asm__ volatile("" : : : "memory");
        } else {
            frame = 0.0f;
        }
        func_0038F5D4(self->group, self->index[0], frame);
        func_0038F5D4(self->group, self->index[1], frame);
        func_0038F5D4(self->group, self->index[2], frame);
        func_0038F5D4(self->group, self->index[3], frame);
    }
    self->updated = 0;
}
