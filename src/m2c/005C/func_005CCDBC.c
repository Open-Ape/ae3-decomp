#include "common.h"

typedef struct Self { u8 pad[0x30]; s128 pos; u8 pad40[0x18]; void *state; } Self;
typedef struct Hit Hit;
struct Hit { void (**vt)(Hit *, Self *, s32, s32, s128); };
typedef struct Entry { Hit *hit; s32 part; } Entry;
typedef struct List { Entry *data; s32 count; u8 flag; } List;

void func_0028552C(void *, s128, void *, u8, f32);
void func_00372300(void **);
void func_003723D8(void **);
void func_0044BE94(List *);

void func_005CCDBC(Self *self)
{
    List list;
    s32 i;
    void **state = &self->state;
    func_00372300(state);
    func_0028552C(&list, self->pos, self, 1, 10.0f);
    for (i = 0; i < list.count; i++) {
        list.data[i].hit->vt[5](list.data[i].hit, self, 0, list.data[i].part, self->pos);
    }
    func_003723D8(state);
    func_0044BE94(&list);
}
