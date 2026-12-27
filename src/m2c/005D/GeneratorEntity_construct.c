#include "common.h"

typedef struct { u64 words[46] __attribute__((aligned(16))); } Data;
typedef struct {
    void *vt;
    u8 pad[0x54];
    f32 timer;
    void *vt2;
    u8 flag;
    int count, limit;
    f32 time;
    u8 done;
    u8 pad71[3];
    u8 sub[12];
    Data data;
    u8 end;
} Task;

extern char D_00718720[], GeneratorEntity_vtable[], GeneratorTrigger_vtable[];
void Entity_construct_base(Task *, char *, int, const Data *, int);
void Timer_set(f32 *, f32);
void RequestFlag_construct(u8 *, int);

void GeneratorEntity_construct(Task *p, const Data *data)
{
    f32 zero = 0.0f;
    Entity_construct_base(p, D_00718720, 0x200, data, 5);
    p->vt = GeneratorEntity_vtable;
    Timer_set(&p->timer, zero);
    p->vt2 = GeneratorTrigger_vtable;
    p->flag = 0;
    p->limit = 9;
    p->count = 9;
    p->time = zero;
    p->done = 0;
    RequestFlag_construct(p->sub, 0);
    p->data = *data;
    p->end = 0;
}
