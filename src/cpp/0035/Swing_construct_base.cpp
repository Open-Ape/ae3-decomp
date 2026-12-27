#include "common.h"

extern "C" void Trail_construct(void *);

struct Owner;

/* Embedded body of SwingAction (its constructor in src/game/player/costume_change.cpp calls the complete-object copy at 0x003539DC). */
struct Swing {
    Owner *owner;
    int state;
    u8 pad[8], data[0x60];
    bool active, done;
    int mode;
    bool paused, ready;
    u8 gap[0x3E];
    f32 start;
    int bc, c0, c4, count, cc, d0, d4, d8, dc, e0, e4;
    f32 e8, ec, f0, f4, f8, fc;
    bool enabled;
    f32 f104, f108, f10c;
    int f110, voiceLine;
    const char *soundName;
    int f11c;
    Swing(Owner *);
};

Swing::Swing(Owner *o) : owner(o), state(0)
{
    Trail_construct(data);
    active = false;
    done = false;
    mode = 0;
    paused = false;
    ready = false;
    start = -1.0f;
    bc = 0;
    c0 = 0;
    count = 10;
    cc = 0;
    d0 = 0;
    d4 = 0;
    d8 = 0;
    e0 = 0;
    e4 = 0;
    e8 = 15.707961f;
    ec = -1.0f;
    f0 = -1.0f;
    f4 = -1.0f;
    f8 = 0;
    fc = -1.0f;
    enabled = false;
    f108 = 999.0f;
    f10c = 10.0f;
    voiceLine = -1;
    soundName = 0;
    f11c = 0;
    f104 = -1.0f;
}
