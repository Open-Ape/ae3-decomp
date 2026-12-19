#include "common.h"

struct Event {
    u128 q[4];
};

class Listener {
public:
    virtual void OnSlot0(Event e);
    virtual void OnSlot1(Event e);
    virtual void OnSlot2(Event e);
    virtual void OnSlot3(Event e);
};

struct Notifier {
    s32 f0;
    s32 f4;
    u32 state;
    s32 fC;
    Listener *listener;
};

extern "C" void func_00239494(Notifier *self, u32 state, Event e);

void func_00239494(Notifier *self, u32 state, Event e)
{
    self->state = state;
    Listener *l = self->listener;
    if (l != 0) {
        switch (state) {
        case 0:
            break;
        case 1: {
            Event ev = e;
            l->OnSlot0(ev);
            break;
        }
        case 2: {
            Event ev = e;
            l->OnSlot2(ev);
            break;
        }
        case 3: {
            Event ev = e;
            l->OnSlot1(ev);
            break;
        }
        case 4: {
            Event ev = e;
            l->OnSlot3(ev);
            break;
        }
        }
    }
}
