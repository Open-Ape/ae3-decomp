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

extern char D_00718720[], D_006B5100[], D_006B5138[];
void func_0020AE70(Task *, char *, int, const Data *, int);
void func_0037A6DC(f32 *, f32);
void func_0037A778(u8 *, int);

void func_005DC7BC(Task *p, const Data *data)
{
    f32 zero = 0.0f;
    func_0020AE70(p, D_00718720, 0x200, data, 5);
    p->vt = D_006B5100;
    func_0037A6DC(&p->timer, zero);
    p->vt2 = D_006B5138;
    p->flag = 0;
    p->limit = 9;
    p->count = 9;
    p->time = zero;
    p->done = 0;
    func_0037A778(p->sub, 0);
    p->data = *data;
    p->end = 0;
}
