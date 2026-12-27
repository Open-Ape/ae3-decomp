// Destructor of the 0x410-byte object owned by Player_destruct_base's class: releases its polymorphic item at +0x40C,
// then destroys the members at +0x404 and +0x3D0. Retail keeps both destructor copies: the base-object one (D2)
// at 0x0034241C and the complete-object one (D1) at 0x00342468.
#include "common.h"
void operator delete(void *) throw();
struct Item {
    virtual ~Item() throw();
};
template <class T> struct Owned {
    T *p;
    ~Owned() throw() { delete p; }
};
struct PlayerEffects {
    u8 pad[0x34];
    ~PlayerEffects() throw();
};
struct DroppedGadgets {
    u8 pad[8];
    ~DroppedGadgets() throw();
};
struct PlayerBody {
    u8 pad[0x3D0];
    PlayerEffects f3D0;
    DroppedGadgets f404;
    Owned<Item> item;
    ~PlayerBody() throw();
};

PlayerBody::~PlayerBody() throw()
{
}
