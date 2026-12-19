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
void func_004DA704(SettingsBlock *) throw();
void func_004DA6CC(StateBlock *) throw();
extern u8 D_006ADB60;
extern s32 D_0064794C;
extern Settings D_0073B3E0;
}

inline SettingsBlock::SettingsBlock() { func_004DA704(this); }
inline StateBlock::StateBlock() { func_004DA6CC(this); }

struct ManagerBase {
    void *vtbl;
    ManagerBase() { vtbl = &D_006ADB60; }
};

struct Manager : ManagerBase {
    u8 pad4[0xC];
    SettingsBlock settings;
    StateBlock state;
};

extern "C" Manager *D_00647948;

extern "C" Manager *func_0020A558(void)
{
    if (D_0064794C <= 0)
        return 0;
    Manager *m = new Manager;
    D_00647948 = m;
    m->settings.s = D_0073B3E0;
    return D_00647948;
}
