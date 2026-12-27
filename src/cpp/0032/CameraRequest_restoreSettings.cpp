#include "common.h"

struct State {
    s32 w[0x1A];
};

struct Data {
    u8 pad[0x204];
    State saved;
    State current;
};

struct Source {
    virtual Data *Get();
};

extern "C" Source *playerCamera_findInterface(void);

/* Restores the player camera's current settings from its normal settings by copying the entire 104-byte block. */
extern "C" void CameraRequest_restoreSettings(void)
{
    Data *d = playerCamera_findInterface()->Get();
    d->saved = d->current;
}
