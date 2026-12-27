/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

struct Tracker { int id, index, count; };
extern "C" {
int SHandle_none(void);
extern Tracker D_006975A0;
}

struct PlayerEffects {
    void *owner;
    s16 slots[6];
    u8 gap[4];
    int a;
    u8 gap18[4];
    int b;
    u8 gap20[16];
    int c;
    PlayerEffects(void *);
};

PlayerEffects::PlayerEffects(void *p)
{
    owner = p;
    slots[5] = -1;
    slots[0] = -1;
    slots[1] = -1;
    slots[2] = -1;
    slots[3] = -1;
    slots[4] = -1;
    c = 0;
    a = 0;
    b = 0;
    Tracker *t = &D_006975A0;
    /* matching device: keep the count and sentinel stores after the returned ID */
    t->id = SHandle_none();
    int count = 4;
    *(volatile int *)&t->count = count;
    t->index = -1;
}
