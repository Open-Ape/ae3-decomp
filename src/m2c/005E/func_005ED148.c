#include "common.h"

typedef struct Hit Hit;
struct Hit { void (**vt)(Hit *, void *, s32, s32, u128); };
typedef struct Entry { Hit *hit; s32 value; } Entry;
typedef struct List { Entry *data; s32 count; s32 pad[2]; } List;
typedef struct Obj { u8 pad0[0x30]; u128 pos; } Obj;

void func_0028552C(void *, s128, f32, void *, u8);
void func_0044BE94(List *);

void func_005ED148(Obj *p)
{
    List list;
    s32 i;
    func_0028552C(&list, p->pos, 10.0f, p, 1);
    for (i = 0; i < list.count; i++) {
        list.data[i].hit->vt[5](list.data[i].hit, p, 0, list.data[i].value, p->pos);
    }
    func_0044BE94(&list);
}
