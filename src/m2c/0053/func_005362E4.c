#include "common.h"

typedef struct UiGroup UiGroup;
void func_0038F5D4(UiGroup *, s32, f32);
extern const s32 D_0072BA50[];

typedef struct {
    UiGroup *group;
    s32 arg;
    s32 pad8[3];
    s32 selected;
} Selector005362E4;

/* Find key in the table and select its index. */
void func_005362E4(Selector005362E4 *p, s32 key) {
    s32 i = 0;
top:
    if (key != D_0072BA50[i]) goto next;
    func_0038F5D4(p->group, p->arg, (f32)i);
    p->selected = i;
    return;
next:
    i++;
    goto top;
}
