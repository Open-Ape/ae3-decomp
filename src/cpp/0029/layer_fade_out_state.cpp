#include "common.h"

struct State {
    s32 unk0;
    bool active;
};

struct Group {
    void *handle;
};

extern "C" {
void func_003622A8(s32, u8);
void func_0038BE60(State *, void (*)(void));
void func_0038D9CC(void *, s32);
void func_0038DA5C(void *, s32);
void func_0038DBF8(void *, f32, u8);
void func_00528290(Group *, s32, f32);
void func_00528454(void *, f32);
void func_0052967C(void *, f32);
void func_00292988(void);

extern State D_00692010;
extern bool D_0069201C;
extern Group *D_00692020;
extern void *D_00692024;
extern void *D_00692028;
extern Group *D_0069202C;
extern f32 D_0073FDB0[8];
extern s32 D_0073FDD0;
extern f32 D_0073FDD4;
}

static inline void SetActive(State *state, s32 on) {
    state->active = on;
}

/* Fades the group and its seven layers out, then hands over to the next state. */
extern "C" void func_002922F4(void) {
    if (!D_00692010.active) {
        func_003622A8(D_0073FDD0, 1);
        D_0073FDD4 = 1.0f;
        SetActive(&D_00692010, 1);
    }

    if (D_0073FDD4 <= 0.2f) {
        D_0073FDD4 = 0.0f;
        func_0038DA5C(D_0069202C->handle, 4);
        D_0069201C = false;
        func_0038BE60(&D_00692010, func_00292988);
    } else {
        D_0073FDD4 = D_0073FDD4 - 0.2f;
    }

    s32 i = 1;
    func_0052967C(D_00692028, D_0073FDD4);
    func_00528454(D_00692024, D_0073FDD4);
    {
        f32 alpha = D_0073FDD4;
        Group *group = D_00692020;
        func_0038D9CC(group->handle, 8);
        func_0038DBF8(group->handle, alpha, 0);
    }
    for (; i < 8; i++) {
        if (D_0073FDB0[i] <= 0.0f) {
            D_0073FDB0[i] = 0.0f;
        } else {
            D_0073FDB0[i] = D_0073FDB0[i] - 0.1f;
        }
        func_00528290(D_00692020, i, D_0073FDB0[i]);
    }
}
