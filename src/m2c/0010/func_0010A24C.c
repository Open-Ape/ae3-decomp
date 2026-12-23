#include "common.h"

typedef struct { s128 a, b; } Name;
typedef struct {
    u8 pad[4];
    f32 length;
    f32 current;
    f32 speed;
    const char *name;
    u8 active;
} Anim;

void *func_00271764(void);
Name Octaword_fromText(const char *);
s32 func_003713F8(void *, Name *);

void func_0010A24C(Anim *self, const char *name, u8 hold, f32 speed)
{
    void *text;
    Name key;
    union { s32 i; f32 f; } len;
    self->active = 1;
    self->speed = speed;
    self->name = name;
    text = func_00271764();
    key = Octaword_fromText(name);
    len.i = func_003713F8(text, &key);
    *(s32 *)&self->length = len.i;
    {
        f32 f = len.f;
        if (f == 0.0f) {
            self->length = speed;
        }
    }
    if (self->length / self->speed < 0.3f && !hold) {
        self->length = speed * 0.3f;
    }
    self->current = self->length;
}
