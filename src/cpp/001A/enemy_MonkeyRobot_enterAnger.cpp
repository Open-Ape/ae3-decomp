#include "common.h"

extern const void *enemy_MonkeyRobot_AngerAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&enemy_MonkeyRobot_AngerAnimContinuation_vtable) {}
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
extern const void *enemy_MonkeyRobot_AngerTimerContinuation_vtable;

struct Handler2 {
    const void *vt;
    Handler2() : vt(&enemy_MonkeyRobot_AngerTimerContinuation_vtable) {}
};

struct State2 {
    void *table;
    u8 pad4[4];
    s32 timer;
    bool flag, pad, active;
    u8 pad13[9];
    Handler *handler;
};

extern "C" f32 game_pictureTime;
extern "C" u8 D_007344E0[];
extern "C" u8 D_00734720[];
extern "C" void Puppet_playClip(void *, void *, s32, s32);

/* Starts the anger animation, rider clip and repeating visibility timer and sets the hit reaction guard. */
extern "C" int enemy_MonkeyRobot_enterAnger(u8 *p)
{
    static Handler handler;
    static Handler2 handler2;
    f32 z = game_pictureTime;
    *(f32 *)(p + 0x6F4) = z;
    *(bool *)(p + 0x7C2) = 1;
    *(f32 *)(p + 0x6F0) = z;
    *(Handler2 **)(p + 0x704) = &handler2;
    *(s32 *)(p + 0x6F8) = 30;
    enemy_ActionMachine_dispatch(p + 0x708, 3);
    *(s32 *)(p + 0x664) = 0;
    *(bool *)(p + 0x668) = 0;
    *(void **)(p + 0x65C) = D_007344E0;
    *(bool *)(p + 0x66A) = 0;
    *(Handler **)(p + 0x674) = &handler;
    enemy_ActionMachine_dispatch(p + 0x680, 3);
    Puppet_playClip(*(void **)(p + 0xAE8), D_00734720, 0, 0);
    *(s32 *)(p + 0x7B8) = 10;
    return 0;
}
