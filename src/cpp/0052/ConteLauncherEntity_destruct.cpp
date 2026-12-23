#pragma interface
#include "common.h"

extern "C" void func_0052656C(void *) throw();
extern "C" void func_005279AC(void *) throw();

struct B_00275BC4 {
    ~B_00275BC4() throw();
};

struct M60_00526E30 {
    unsigned char raw[0x250];
    ~M60_00526E30() throw() { func_005279AC(this); }
};

struct M2B0_00526E30 {
    unsigned char raw[0x2F8];
    ~M2B0_00526E30() throw() { func_0052656C(this); }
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
    B_00275BC4 **items;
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
