#include "common.h"

struct List { s32 pad[2]; f32 end; };
struct Group {
    List *list;
    s32 pad04[6];
    bool enabled;
    s32 value;
    bool active, flag;
    f32 x, y, start, unk34, end;
    u64 mask, mask2, flags;
};

extern "C" {
void *_Znwj(u32);
void func_0038D2DC(Group *, void *);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void *func_0038FCC4(void *, const char *, const char *, const char *);
extern void *D_006A3320;
extern char D_006F7530[];
}

extern "C" void func_002B43A0(Group *p, const char *a, const char *b, s32 mode)
{
    if (!p->enabled) {
        p->value = 0;
        p->x = 0;
        p->mask = 0;
        p->y = 1.0f;
        p->flag = true;
        p->flags = 0;
        if (!D_006A3320) D_006A3320 = _Znwj(1);
        func_0038D2DC(p, func_0038FCC4(D_006A3320, b, a, D_006F7530));
        func_0038D610(p, mode);
        func_0038DA5C(p, 12);
        p->enabled = true;
        f32 end = p->list->end;
        p->start = end;
        p->end = end;
    }
}
