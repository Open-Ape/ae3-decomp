#include "common.h"

/* Layout inferred from the two groups and five slot lookups in the constructor. */
struct UiGroup;
struct IconSprite {
    u8 pad[0x64];
    f32 u0, v0, u1, v1;
};

struct IconPanel {
    s32 dirty;
    s32 state;
    f32 alpha;
    UiGroup *group;
    s32 id[5];
    f32 progress;
    f32 angle;
    bool active;
    UiGroup *second;
};

extern "C" {
extern const char D_006F7040[], D_006F7090[];
void func_0038D950(UiGroup *, int, int, void *);
void func_0038D9CC(UiGroup *, s32);
void func_0038DB5C(UiGroup *, s32, f32);
void func_0038DBF8(UiGroup *, f32, u8);
void func_0038DC78(UiGroup *, s32, f32, u8);
void func_0038DEB0(UiGroup *, s32, s32, f32, f32, f32);
IconSprite *func_0038EBA0(UiGroup *, s32);
void func_0038EC34(UiGroup *, s32, f32, f32);
void func_0038F6A8(UiGroup *, s32, f32, f32, f32, f32);
void func_0038F998(UiGroup *, s32, f32, f32);
f32 sinf(f32);
}

/* matching device: expose the common switch tails to the compiler. */
static inline __attribute__((always_inline)) void pulseIcon(IconPanel *p) {
    f32 pulse = sinf(p->angle) * 0.2f;
    func_0038D9CC(p->group, 12);
    func_0038DBF8(p->group, p->alpha, 0);
    func_0038F998(p->group, p->id[0], pulse + 1.2f, pulse + 1.2f);
    func_0038EC34(p->group, p->id[0], 0.0f, -0.05f);
    if (p->active) {
        func_0038DEB0(p->group, p->id[0], 1, 2.0f, 2.0f, 2.0f);
        func_0038DC78(p->group, p->id[0], p->alpha + 0.2f, 0);
    } else {
        func_0038DEB0(p->group, p->id[0], 1, 1.0f, 1.0f, 1.0f);
        func_0038DC78(p->group, p->id[0], p->alpha, 0);
    }
    func_0038DC78(p->group, p->id[1], p->alpha * 0.3f, 0);
    func_0038EC34(p->group, p->id[1], -0.24f + p->progress * 0.24f, 0.0f);
    func_0038EC34(p->group, p->id[2], -0.24f + p->progress * 0.24f, 0.0f);
    func_0038EC34(p->group, p->id[3], -0.24f + p->progress * 0.24f, 0.0f);
    func_0038EC34(p->group, p->id[4], -0.24f + p->progress * 0.24f, 0.0f);
    func_0038F998(p->group, p->id[1], p->progress * 0.2f + 0.8f, p->progress * 0.8f + 0.2f);
    func_0038F998(p->group, p->id[2], p->progress * 0.2f + 0.8f + pulse, p->progress * 0.8f + 0.2f + pulse);
    func_0038F998(p->group, p->id[3], p->progress * 0.2f + 0.8f, p->progress * 0.8f + 0.2f);
    func_0038F998(p->group, p->id[4], p->progress * 0.2f + 0.8f, p->progress * 0.8f + 0.2f);
}

extern "C" void func_002B0914(IconPanel *p) {
    switch (p->state) {
    case 0:
        if (p->progress > 0.0f) {
            func_0038D9CC(p->group, 12);
            func_0038DBF8(p->group, p->alpha, 0);
            func_0038F998(p->group, p->id[0], 14.0f - p->progress * 14.0f + 1.2f, p->progress * 0.2f * 2.0f);
            func_0038EC34(p->group, p->id[0], 0.0f, -0.05f);
            func_0038DB5C(p->group, p->id[0], p->alpha);
            func_0038DC78(p->group, p->id[1], p->alpha * 0.3f, 0);
            func_0038EC34(p->group, p->id[1], -0.24f + p->progress * 0.24f, 0.0f);
            func_0038EC34(p->group, p->id[2], -0.24f + p->progress * 0.24f, 0.0f);
            func_0038EC34(p->group, p->id[3], -0.24f + p->progress * 0.24f, 0.0f);
            func_0038EC34(p->group, p->id[4], -0.24f + p->progress * 0.24f, 0.0f);
            func_0038F998(p->group, p->id[1], p->progress * 0.2f + 0.8f, p->progress * 0.8f + 0.2f);
            func_0038F998(p->group, p->id[2], p->progress * 0.2f + 0.8f, p->progress * 0.8f + 0.2f);
            func_0038F998(p->group, p->id[3], p->progress * 0.2f + 0.8f, p->progress * 0.8f + 0.2f);
            func_0038F998(p->group, p->id[4], p->progress * 0.2f + 0.8f, p->progress * 0.8f + 0.2f);
        }
        break;
    case 1:
        func_0038D950(p->group, p->id[0], (int)D_006F7040, (void *)4);
        func_0038F6A8(p->group, p->id[0], 0.0f, 1.0f, 0.0f, 0.0f);
        pulseIcon(p);
        break;
    case 3: {
        /* matching device: retain the shared floating-point zero. */
        register f32 zero asm("$f20") = 0.0f;
        func_0038D950(p->group, p->id[0], (int)D_006F7090, (void *)4);
        IconSprite *sprite = func_0038EBA0(p->group, p->id[0]);
        sprite->u0 = 0.5f;
        sprite->v0 = zero;
        sprite->u1 = 1.0f;
        sprite->v1 = 0.19999999f;
        pulseIcon(p);
        break;
    }
    case 4: {
        /* matching device: retain the shared floating-point zero. */
        register f32 zero asm("$f20") = 0.0f;
        func_0038D950(p->group, p->id[0], (int)D_006F7090, (void *)4);
        IconSprite *sprite = func_0038EBA0(p->group, p->id[0]);
        sprite->u0 = zero;
        sprite->v0 = zero;
        sprite->u1 = 0.5f;
        sprite->v1 = 0.19999999f;
        pulseIcon(p);
        break;
    }
    case 5:
        func_0038D9CC(p->second, 12);
        func_0038DBF8(p->second, p->alpha, 0);
        break;
    }
    p->dirty = 0;
    p->active = false;
}
