#include "common.h"

typedef struct {
    void *group;
    u8 pad[8];
    f32 time;
    u32 unused;
    s32 first, second;
    s8 current, next;
    f32 a, b;
} State;

f32 func_002ABCB4(u8 *);
void func_0038D9CC(void *, s32);
void func_0038DAC8(void *, s32, u32);
void func_0038DBF8(void *, f32, u8);
void func_0038EC34(void *, s32, f32, f32);
void func_0038F10C(void *, f32);
void func_0038F5D4(void *, s32, f32);
void func_0038F998(void *, s32, f32, f32);
extern u8 *D_006A3318;

void func_002AEE28(State *s)
{
    func_0038D9CC(s->group, 8);
    func_0038F10C(s->group, s->time);
    if (s->current == 0) {
        s->current = s->next;
        func_0038DAC8(s->group, s->second, 12);
        func_0038EC34(s->group, s->first, 0.0f, -(s->b * 0.01f));
        func_0038F998(s->group, s->first, 1.0f, s->b * 0.1f + 1.0f);
    } else {
        func_0038EC34(s->group, s->first, 0.0f, -(s->a * 0.01f));
        func_0038F998(s->group, s->first, 1.0f, s->a * 0.1f + 1.0f);
        func_0038EC34(s->group, s->second, 0.0f, -(s->b * 0.01f));
        func_0038F998(s->group, s->second, 1.0f, s->b * 0.1f + 1.0f);
    }
    func_0038F5D4(s->group, s->first, s->current);
    func_0038F5D4(s->group, s->second, s->next);
    func_0038DBF8(s->group, func_002ABCB4(D_006A3318), 0);
}
