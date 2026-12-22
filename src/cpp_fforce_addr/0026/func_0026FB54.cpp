/* Reset the player status to the values of a new game. */
#include "common.h"

/* The enum types are inferred: stores through them are ordered apart from the s32 stores. */
enum Costume { COSTUME_0 };
enum Gadget { GADGET_0, GADGET_1, GADGET_2 };
enum AmmoType { AMMO_0 };
enum ItemState { ITEM_NONE, ITEM_LOCKED, ITEM_OWNED };

extern "C" {
/* std::fill for ItemState, s32 and u8 */
void func_00517E34(ItemState *, ItemState *, const ItemState &);
void func_00517E54(s32 *, s32 *, const s32 &);
void func_00517E74(u8 *, u8 *, const u8 &);
}

struct Gear {
    Costume costume;
    s32 timer;
    f32 energy, capacity;
    ItemState costumes[8], gadgets[12];
    Gadget assigned[4];

    void reset()
    {
        costume = COSTUME_0;
        timer = 0;
        energy = 100.0f;
        capacity = 100.0f;
        func_00517E34(costumes, costumes + 8, ITEM_LOCKED);
        func_00517E34(gadgets, gadgets + 12, ITEM_LOCKED);
        costumes[0] = ITEM_OWNED;
        gadgets[2] = ITEM_OWNED;
        assigned[1] = GADGET_2;
        assigned[3] = GADGET_0;
        assigned[2] = GADGET_0;
        assigned[0] = GADGET_0;
    }
};

struct Ammo {
    Gadget current;
    AmmoType type;
    s32 count[3], max[3];

    void reset()
    {
        current = GADGET_1;
        type = AMMO_0;
        func_00517E54(count, count + 3, 0);
        func_00517E54(max, max + 3, 9);
    }
};

struct Unlocks {
    s32 current;
    ItemState state[4];

    void reset()
    {
        current = 0;
        func_00517E34(state, state + 4, ITEM_LOCKED);
        state[0] = ITEM_OWNED;
    }
};

struct Status {
    s32 type, left;
    f32 life;
    Gear gear;
    Ammo ammo;
    Unlocks cars, dances;
    s32 chips, maxChips;
    u8 flags[0x23A], extraFlags[0x103];
};

extern "C" void func_0026FB54(Status *self)
{
    self->left = 3;
    self->life = 100.0f;
    self->gear.reset();
    self->ammo.reset();
    self->cars.reset();
    self->dances.reset();
    self->chips = self->maxChips = 0;
    func_00517E74(self->flags, self->flags + 0x23A, 0);
    func_00517E74(self->extraFlags, self->extraFlags + 0x103, 0);
    self->extraFlags[0xE5] = 1;
}
