#include "common.h"

/* Returns the action that follows `current`: the driver's choice, or a pending record for two listed action ids.
   Field names are guesses from their use here. */
struct ActionId {
    s32 type;
    s32 value;
};

struct Driver {
    struct Table {
        s32 pad0[4];
        void *(*next)(Driver *);
    } *table;
};

struct Owner {
    char pad0[0x30];
    s32 ready;
};

struct Pending {
    const char *name;
    bool active;
    s32 value;
    char padC[0x14];
};

struct Action {
    s32 pad0;
    Owner *owner;
    char pad8[0x18];
    ActionId id;
    Driver *driver;
    char pad2C[6];
    u8 locked;
    char pad33[0x5D];
    Pending *pending;

    /* An id of type 0 matches whatever its value is. */
    bool is(const ActionId &other) const {
        return id.type == other.type && (id.value == other.value || id.type == 0);
    }
    bool isNot(const ActionId &other) const { return !is(other); }
};

extern "C" {
extern ActionId D_00704DF8;
extern ActionId D_00704DF0;
extern const char *monkey_parryMagic;

void *_Znwj(u32);

/* The player strikes at the monkey: a mad or alarmed one that has a known place in the navigation mesh begins a parry,
 * unless the running process has answered already. */
void *monkey_NormalProcess_startParry(Action *self, s32 unused, void *current) {
    void *next;

    if (self->driver) {
        next = self->driver->table->next(self->driver);
    } else {
        next = current;
    }
    if (self->locked || self->pending || next != current) {
        return next;
    }
    if (self->isNot(D_00704DF8) && self->isNot(D_00704DF0)) {
        return next;
    }
    if (!self->owner->ready) {
        return next;
    }

    Pending *pending = (Pending *)_Znwj(sizeof(Pending));
    pending->name = monkey_parryMagic;
    pending->active = true;
    pending->value = 0;
    self->pending = pending;
    return pending;
}
}
