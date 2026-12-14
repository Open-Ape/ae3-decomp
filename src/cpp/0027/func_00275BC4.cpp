// func_00275BC4 and func_00275C90: destructor of a class without vtable (base-object and complete-object copies).
// Frees its buffers, unlinks itself from its owner and deletes the owner when that was the last user.
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

extern "C" {
extern void func_002801EC(void *, void *) throw();
extern void func_00519734(void *, void *) throw();
}
void operator delete(void *) throw();

struct B_0051972C { ~B_0051972C(); };
struct B_0025E9EC { ~B_0025E9EC() throw(); };

struct B_00274E84 {
    u8 pad00[0xC];
    u8 users[4];
    s32 count;
    ~B_00274E84() throw();
};

struct Slot {
    u8 *buffer;
    u8 pad04[0x48];
};

struct B_00275BC4 : B_0051972C {
    u8 pad00[0x14];
    B_00274E84 *owner;
    void *f18;
    void *f1C;
    u8 pad20[0xA4];
    B_0025E9EC *fC4;
    u8 padC8[8];
    u8 *fD0;
    u8 padD4[0x14];
    Slot slots[2];
    ~B_00275BC4();
};

B_00275BC4::~B_00275BC4()
{
    func_002801EC(f18, f1C);
    for (s32 i = 0; i < 2; i++) {
        delete slots[i].buffer;
    }
    if (fD0) {
        delete fD0;
    }
    delete fC4;
    func_00519734(owner->users, this);
    if (owner->count == 0) {
        delete owner;
    }
}
