#include "common.h"

s32 func_0010ECFC(void *, const char *);
s32 func_0010EE38(u8 *, const char *);
void func_0023C41C(void *, void *, void *, f32);
void func_0023C578(void *, void *, void *, void *);
void func_0023C860(s16 *, s32, f32);
void func_0023C87C(s16 *, s32, f32);
s32 func_0023CAA4(void *, s32);
f32 func_0023CAC8(s32, s32);
f32 func_0023CAD8(s32, s32);

/* Layout inferred from the two name lookups and the animator calls. */
typedef struct {
    const char *name;
    const char *path;
    u8 pad[4];
    u8 flag;
    u8 tail[3];
} Entry;

typedef struct {
    u8 pad[0xFC];
    s16 *animator;
} Model;

typedef struct {
    u8 pad[0x1C];
    Model *model;
    u8 pad20[0xD0];
    u8 flag;
    u8 padF1[0xD7];
    s32 mode;
    u8 pad1CC[8];
    Entry *entries;
    s32 count;
    s32 selected;
} State;

void func_0010F074(State *self, const char *firstName, const char *secondName)
{
    void *first = (void *)func_0010ECFC(self, firstName);
    void *second = (void *)func_0010ECFC(self, secondName);
    s16 *animator = self->model->animator;
    /* matching device: stage the lookup name in a1 in each arm. */
    register const char *name asm("a1");
    s32 mode;

    if (!self->mode) {
        f32 value = func_0023CAC8((s32)animator, 0);
        func_0023C578(animator, first, second, (void *)func_0023CAA4(animator, 0));
        func_0023C87C(animator, 2, value);
        func_0023C860(animator, 2, 1.0f);
        name = firstName;
        mode = 1;
    } else {
        f32 value = func_0023CAD8((s32)animator, 1);
        func_0023C41C(animator, first, second, 0.0f);
        func_0023C860(animator, 1, value);
        name = firstName;
        mode = 2;
    }
    self->mode = mode;
    s32 index = func_0010EE38((u8 *)self, name);
    self->selected = index;
    self->flag = self->entries[index].flag;
}
