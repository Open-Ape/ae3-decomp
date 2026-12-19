#include "common.h"

typedef struct UiGroup UiGroup;

typedef struct {
    UiGroup *group;
    s32 x4;
    f32 alpha;
    s32 digitA;
    s32 digitB;
    s32 digitC;
} Counter004EDA54;

typedef struct {
    s32 x0;
    s32 value;
} CounterState004EDA54;

extern CounterState004EDA54 D_00647C48;
void func_0038D9CC(UiGroup *, s32);
void func_0038EFC8(UiGroup *, f32);
void func_0038DAC8(UiGroup *, s32, s32);
void func_0038F5D4(UiGroup *, s32, f32);

/* Show the counter as one digit below ten, otherwise as tens and units. */
void func_004EDA54(Counter004EDA54 *c) {
    func_0038D9CC(c->group, 8);
    func_0038EFC8(c->group, c->alpha);
    if (D_00647C48.value >= 10) {
        func_0038DAC8(c->group, c->digitA, 8);
        func_0038F5D4(c->group, c->digitB, (f32)(D_00647C48.value / 10));
        func_0038F5D4(c->group, c->digitC, (f32)(D_00647C48.value % 10));
    } else {
        func_0038F5D4(c->group, c->digitA, (f32)D_00647C48.value);
        func_0038DAC8(c->group, c->digitB, 8);
        func_0038DAC8(c->group, c->digitC, 8);
    }
}
