// Constructor of a slot table header: clears the 32-byte name and the state bytes; the sixteen entries have an
// empty constructor. Retail keeps both constructor copies: the base-object one (C2) at 0x003A57A8 and the
// complete-object one (C1) at 0x003A57F4.
#include "common.h"

struct Entry_003A57A8 {
    u8 pad[0x10];
    Entry_003A57A8() {}
};

struct Name_003A57A8 {
    u128 a, b;
    Name_003A57A8()
    {
        a = 0;
        b = 0;
    }
};

struct VehicleEntitySettings {
    Name_003A57A8 name;
    bool f20;
    s32 f24;
    bool f28;
    bool f29;
    Entry_003A57A8 entries[16];
    VehicleEntitySettings();
};

VehicleEntitySettings::VehicleEntitySettings() : f20(false), f24(0), f28(false), f29(false)
{
}
