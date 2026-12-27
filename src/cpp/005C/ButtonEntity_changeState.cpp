#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 q[2];
};

/* Layouts and names are inferred from the field accesses. */
struct Switch {
    virtual void set(bool);
    u8 enabled;
};
struct Self {
    u8 pad[0x80], data[0xA8], visible, pad129[0x6B], mark, pad195[11];
    Name name;
    u8 first, pad1C1[0x4F], second, pad211[0x2F], third, pad241[15];
    Switch toggle;
    u8 pad258[0x1F8], marked, pad451[11], target[1];
};

/* True when both halves of the name are zero. */
static inline bool unnamed(Self *self)
{
    bool r = false;
    if (emptyName(self->name.q[0]))
        r = emptyName(self->name.q[1]);
    return r;
}

extern "C" {
void *getGameValues();
/* matching device: the matched definition returns the address as s32. */
void *getAreaValues();
void Octaword_fromText(Name *, const char *);
/* matching device: the matched definition declares the name address as s32. */
void Variables_setNumber(void *, void *, s32);
void playSoundIfNamed(const Name &);
void MessagePipe_send(void *, const Name &);
extern Name D_00716D80, D_00716DA0, D_00716DC0, D_00716DE0;
extern char D_00716E00[];

static inline void enable(void *flags, void *name)
{
    /* matching device: set the value argument before the name argument. */
    register s32 on asm("a2") = 1;
    Variables_setNumber(flags, name, on);
}

/* Switches the button from on to off or back, with message and sound, and notes for the area, and if wanted for the
 * saved game, that it was used. */
void ButtonEntity_changeState(Self *self)
{
    Name key, name;
    bool on = !self->toggle.enabled;
    Switch *toggle = &self->toggle;
    toggle->set(on);
    Octaword_fromText(&key, D_00716E00);
    MessagePipe_send(self->target, key);
    if (self->visible) {
        key = D_00716D80;
        playSoundIfNamed(key);
    }
    for (s32 i = 0; i < 2; i++)
        key.q[i] = 0;
    if (unnamed(self)) {
        s32 mode = self->first ? 1 : self->third ? 2 : 0;
        switch (mode) {
        case 0:
            name = D_00716DA0;
            playSoundIfNamed(name);
            break;
        case 1:
            name = D_00716DC0;
            playSoundIfNamed(name);
            break;
        case 2:
            name = D_00716DE0;
            playSoundIfNamed(name);
            break;
        }
    } else {
        name = self->name;
        playSoundIfNamed(name);
    }
    enable(getAreaValues(), self->data);
    if (self->second)
        Variables_setNumber(getGameValues(), self->data, 1);
    if (self->mark)
        self->marked = 1;
}
}
