#include "common.h"

struct Name {
    u128 a, b;
    Name(const Name &n)
    {
        /* matching device: keep the low half in t6 while reading and storing the high half. */
        register u128 low asm("t6") = n.a;
        u128 hi = n.b;
        asm("" : "+r"(hi));
        *(volatile u128 *)&b = hi;
        a = low;
    }
};

/* Layout inferred from the two name copies and the final target lookup. */
struct Target { u8 pad[0xFC]; s32 id; };
struct Data {
    u8 pad[0x140];
    Name active;
    u8 gap[0x1F0];
    Name next;
    u8 gap2[0x70];
    Name initial;
    u8 gap3[0x24C];
    Target *target;
    s32 counter;
};
struct Owner { u8 pad[0x14]; Data *data; };
struct State_waitfortouch { u8 pad[0x14]; Owner *owner; };

extern "C" {
extern const Name D_0071B380;
void Animator_setMotionByName(s32, s32);
}

extern "C" void State_waitfortouch_onFirstPreDraw(State_waitfortouch *self)
{
    /* matching device: keep the owner reload between the two destination stores. */
    volatile Owner *owner = self->owner;
    Data *first = owner->data;
    Name key(D_0071B380);
    *(volatile u128 *)&first->initial.a = key.a;
    Data *data = owner->data;
    u128 hi = *(volatile u128 *)&key.b;
    first->initial.b = hi;

    /* matching device: load the target before forming the key address, after the high half reload. */
    register Target *target asm("t6");
    Name *next;
    __asm__("lw %0,%3\n\taddiu %1,%2,0x350"
            : "=&r"(target), "=r"(next)
            : "r"(data), "m"(data->target), "r"(hi));
    data->active = data->next;
    Animator_setMotionByName(target->id, (s32)next);
    self->owner->data->counter = 0;
}
