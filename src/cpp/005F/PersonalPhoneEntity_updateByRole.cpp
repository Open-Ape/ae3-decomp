#include "m2c_ee_packed.h"
#include "name_compare.h"

struct Name { s128 lo, hi; };

/* The phone object of PersonalPhoneEntity_updateReceiver. Its role name selects the update. */
struct Self {
    u8 pad[0xC0];
    Name role;
    s32 is(const Name &key) const { return sameName(role.lo, key.lo) && sameName(role.hi, key.hi); }
    s32 kind() const;
};

extern "C" {
extern const char D_0071A3E8[], D_0071A3F8[]; /* receiver, transmitter */
void Octaword_fromText(Name *, const char *);
void PersonalPhoneEntity_updateTransmitter(Self *);
void PersonalPhoneEntity_updateReceiver(Self *);
}

/* 1 for a receiver, 0 for a transmitter. The original reads the result before it is set when the role is neither. */
inline s32 Self::kind() const
{
    s32 result;
    Name key;
    if (Octaword_fromText(&key, D_0071A3E8), is(key))
        result = 1;
    else if (Octaword_fromText(&key, D_0071A3F8), is(key))
        result = 0;
    return result;
}

/* Runs one step of the behaviour that fits the kind of telephone, receiver or transmitter. */
extern "C" void PersonalPhoneEntity_updateByRole(Self *self)
{
    if (self->kind() == 0)
        PersonalPhoneEntity_updateTransmitter(self);
    else if (self->kind() == 1)
        PersonalPhoneEntity_updateReceiver(self);
}
