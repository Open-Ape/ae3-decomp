#include "common.h"

/* Menu step: waits ten updates, takes the result of the finished child page, or opens the child page for the current
   entry. Field names are guesses from their use here. */
struct Entry {
    s32 name;
    s32 unk4;
    s32 unk8;
    s32 kind;
    s32 unk10;
    s32 unk14;
};

struct Child {
    virtual ~Child();
    virtual void update();

    u8 pad4[8];
    s32 result;
    bool finished;
    u8 pad11[0x5F];
    u128 name[2];
};

struct Menu {
    void *vtable;
    Entry *entry;
    u8 pad8[0x108];
    bool closing;
    u8 pad111[0x33];
    Child *child;
    u8 pad148[0x68];
    u8 entryName[0x20];
    u128 resultName[2];
    u8 pad1F0[8];
    s32 updates;
    s32 result;
};

extern "C" {
void *_Znwj(u32);
void func_0029B0C8(Menu *);
void func_0029B0F4(Menu *);
Entry *func_0029B8F8(void *name);
void func_0029ACDC(Menu *, Child *); /* replaces the child page */
/* Constructors of the three child pages. */
void func_002966C0(Child *, s32, s32, s32, s32, Menu *, s32);
void func_002980EC(Child *, Menu *);
void func_00299A68(Child *, Menu *);

void func_0052C58C(Menu *self) {
    if (self->closing) {
        return;
    }
    func_0029B0C8(self);
    func_0029B0F4(self);
    if (self->updates++ < 10) {
        return;
    }

    if (self->child) {
        self->child->update();

        Child *child = self->child;
        if (!child->finished) {
            return;
        }
        self->resultName[0] = child->name[0];
        self->result = child->result;
        self->resultName[1] = child->name[1];
        delete child;
        self->child = NULL;
        self->closing = true;
        return;
    }
    if (self->closing) {
        return;
    }

    Entry *entry = func_0029B8F8(self->entryName);
    self->entry = entry;
    /* The last case has no break: another statement after its call keeps the three calls from being merged. */
    switch (entry->kind) {
    case 5: {
        Child *child = (Child *)_Znwj(0x180);
        func_00299A68(child, self);
        func_0029ACDC(self, child);
        break;
    }
    default: {
        Child *child = (Child *)_Znwj(0x180);
        func_002966C0(child, entry->unk14, entry->unk8, entry->unk4, entry->kind, self, entry->unk10);
        func_0029ACDC(self, child);
        break;
    }
    case 4: {
        Child *child = (Child *)_Znwj(0x170);
        func_002980EC(child, self);
        func_0029ACDC(self, child);
    }
    }
}
}
