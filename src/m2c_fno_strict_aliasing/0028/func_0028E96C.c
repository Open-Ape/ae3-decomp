/* matching device: -fno-strict-aliasing preserves the instruction order and register allocation. */
#include "common.h"

typedef struct { u8 pad[8]; f32 frames; } Animation;
typedef struct { Animation *anim; } Group;
typedef struct {
    Group *group[32];
    s32 state[32], flags[32], index[32];
    f32 scale[32], time[32];
    s32 next[32];
    f32 end[32];
    s32 a[32], b[32];
} Slots;
typedef struct { s32 pad; Slots slots; } Menu;

void func_0028EA8C(Menu *, s32);
void func_0038DA5C(void *, s32);
s32 func_0038E4BC(void **, const char *);

void func_0028E96C(Menu *m, s32 i, s32 j, const char *name)
{
    Slots *s = &m->slots;
    if (s->group[j]) {
        if (s->group[i] && s->index[i] == -1)
            func_0028EA8C(m, i);
        s->group[i] = s->group[j];
        func_0038DA5C(s->group[i], 4);
        s->state[i] = 0;
        s->flags[i] = 15;
        s->index[i] = func_0038E4BC((void **)s->group[i], name);
        s->scale[i] = 1.0f;
        s->end[i] = s->group[i]->anim->frames - 1.0f;
        s->next[i] = 0;
        s->time[i] = 0.0f;
        s->a[i] = 0;
        s->b[i] = 0;
    }
}
