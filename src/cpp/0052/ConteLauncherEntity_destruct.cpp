#pragma interface
#include "common.h"

extern "C" void ConteEvent_destruct(void *) throw();
extern "C" void ConteScreen_destruct(void *) throw();

struct Puppet {
    ~Puppet() throw();
};

struct M60_00526E30 {
    unsigned char raw[0x250];
    ~M60_00526E30() throw() { ConteScreen_destruct(this); }
};

struct M2B0_00526E30 {
    unsigned char raw[0x2F8];
    ~M2B0_00526E30() throw() { ConteEvent_destruct(this); }
};

struct Entity {
    virtual ~Entity() {}
};

struct ConteLauncherEntity : Entity {
    virtual ~ConteLauncherEntity();
    unsigned char reserved_4[0x5C];
    M60_00526E30 m60;
    M2B0_00526E30 m2B0;
    char *buf5A8;
    unsigned char pad5AC[8];
    s32 count;
    Puppet **items;
    char *buf5BC;
};

ConteLauncherEntity::~ConteLauncherEntity() {
    for (s32 i = 0; i < count; i++) {
        delete items[i];
    }
    delete[] buf5BC;
    delete[] (char *)items;
    delete[] buf5A8;
}
