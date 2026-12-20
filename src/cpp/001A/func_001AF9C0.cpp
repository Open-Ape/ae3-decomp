#include "common.h"

/* Layouts inferred from the 64-byte argument copy, virtual slot 2 and the word at +0xC. */
struct Entry {
    u8 pad[0xC];
    s32 handle;
};

struct Node {
    virtual void unk0();
    virtual void unk4();
    virtual Entry *find(u128 key);
};

struct Ref {
    Node *node;
    u8 pad[0x3C];
} __attribute__((aligned(16)));

struct Owner {
    u8 pad0[4];
    u8 ref[8];
    u8 found;
};

extern "C" {
extern const u128 D_006D4AE0;
s32 func_00221668(s32);
void *func_0020B3F4(void *, void *);
void func_001AF9C0(Owner *self, Ref ref);
}

void func_001AF9C0(Owner *self, Ref ref)
{
    if (func_00221668(ref.node->find(D_006D4AE0)->handle)) {
        self->found = 1;
    }
    func_0020B3F4(self->ref, NULL);
}
