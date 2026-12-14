#include "common.h"

typedef struct { int id; u8 *target; void *owner; f32 time, total; } Event;
s32 func_002216C0(void *);
void func_0017F138(void *, f32);
int func_0018B5E8(void *, int);

int func_001A8F60(Event *e)
{
    *(s32 *)(e->target + 0x6BC) = 0;
    f32 rate = func_002216C0(e->owner) ? 0.35f : 0.5f;
    func_0017F138(e->target + 0x69C, rate);
    func_0018B5E8(e->target + 0x6C0, 3);
    if (e->time > 0)
        e->total += *(f32 *)(e->target + 0x380) * 0.5f;
    e->time = 0.5f;
    return 0;
}
