#include "common.h"

/* Creates the manager singleton when D_0064794C is positive and copies the default settings into it. */

struct Settings {
    u128 w[9];
};

struct SettingsBlock {
    Settings s;
    SettingsBlock();
};

struct StateBlock {
    u8 data[0x110];
    StateBlock();
};

extern "C" {
void StageIntroSettings_construct(SettingsBlock *) throw();
void DemoCameraPlayer_construct(StateBlock *) throw();
extern u8 StageIntroEvent_vtable;
extern s32 D_0064794C;
extern Settings D_0073B3E0;
}

inline SettingsBlock::SettingsBlock() { StageIntroSettings_construct(this); }
inline StateBlock::StateBlock() { DemoCameraPlayer_construct(this); }

struct ManagerBase {
    void *vtbl;
    ManagerBase() { vtbl = &StageIntroEvent_vtable; }
};

struct Manager : ManagerBase {
    u8 pad4[0xC];
    SettingsBlock settings;
    StateBlock state;
};

extern "C" Manager *D_00647948;

/* Makes the event with the camera intro of a stage, or returns 0 if no script of the stage has asked for one. */
extern "C" Manager *StageIntroEvent_create(void)
{
    if (D_0064794C <= 0)
        return 0;
    Manager *m = new Manager;
    D_00647948 = m;
    m->settings.s = D_0073B3E0;
    return D_00647948;
}
