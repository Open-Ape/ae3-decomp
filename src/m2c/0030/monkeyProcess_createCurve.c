#include "common.h"

typedef struct { u64 words[22] __attribute__((aligned(16))); } Data;
typedef struct {
    void *vt, *owner;
    u8 a, b;
    Data data;
    u8 flag;
} Task;

extern char monkey_CurveProcess_vtable[];
void *_Znwj(u32);
Task *monkeyProcess_createCurve(void *owner, const Data *data, u8 a, u8 b)
{
    Task *p = _Znwj(sizeof(Task));
    p->owner = owner;
    p->a = a;
    p->vt = monkey_CurveProcess_vtable;
    p->b = b;
    p->data = *data;
    p->flag = 0;
    return p;
}
