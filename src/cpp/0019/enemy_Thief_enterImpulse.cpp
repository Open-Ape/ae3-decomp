#include "common.h"

extern const void *enemy_Thief_ImpulseMoveContinuation_vtable;

/* The handler tables, body position and state fields are inferred from the two requests. */
struct Handler {
    const void *vt;
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);
extern const void *enemy_Thief_ImpulseAnimContinuation_vtable;

struct Handler2 {
    const void *vt;
};

struct Name {
    u128 low, high;
} __attribute__((aligned(16)));
struct Point {
    u128 q;
    /* matching device: materialize the position copy before the first call. */
    Point(const Point &o) : q(o.q) {}
};
struct Body {
    u8 pad[0x40];
    Point pos;
};
extern "C" s32 enemySound_playAt(void *, const Name &, const Point &, f32);

extern s8 D_00732EB0, D_00732EB8;
extern Handler D_00732EC0;
extern Handler2 D_00732EC8;
extern const Name D_006D1930, D_006D1950;
extern "C" void *Puppet_getMatrix(Body *);
extern "C" int enemyEffect_playWithMatrix(void *, const Name &, void *, s32);

/* Cancels the previous move and prepares the dash callbacks, animation, sound and running effect. */
extern "C" int enemy_Thief_enterImpulse(u8 *p)
{
    if (!D_00732EB0) {
        D_00732EB0 = 1;
        D_00732EC0.vt = &enemy_Thief_ImpulseMoveContinuation_vtable;
    }
    if (!D_00732EB8) {
        D_00732EB8 = 1;
        D_00732EC8.vt = &enemy_Thief_ImpulseAnimContinuation_vtable;
    }

    Name n;
    Point pt = (*(Body **)(p + 0x2C))->pos;
    n = D_006D1930;
    enemySound_playAt(p + 0x900, n, pt, 1.0f);
    *(Handler **)(p + 0x498) = 0;
    enemy_ActionMachine_dispatch(p + 0x4A4, 1);
    *(Handler **)(p + 0x498) = &D_00732EC0;

    State *state = (State *)(p + 0x598);
    state->item = (*(Table **)(p + 0xA0))->get(7);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler2 **)(p + 0x5CC) = &D_00732EC8;
    enemy_ActionMachine_dispatch(p + 0x5D8, 3);

    *(s32 *)(p + 0x740) = 0;
    n = D_006D1950;
    /* matching device: finish the name copy before loading the body for the last call. */
    while (0) {}
    enemyEffect_playWithMatrix(p + 0x904, n, Puppet_getMatrix(*(Body **)(p + 0x2C)), 1);
    return 0;
}
