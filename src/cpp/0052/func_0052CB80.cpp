#include "common.h"

/* Layouts follow the update function in func_0052CE28.cpp; field names are inferred. */
struct Name { s128 lo, hi; };
struct Item {
    u8 pad[0x30];
    f32 end;
};
struct Dialog;
struct DialogVtable {
    void *unk0;
    void (*destroy)(Dialog *);
    void (*update)(Dialog *);
};
struct Dialog {
    DialogVtable *vt;
    u8 pad4[0xC];
    bool done;
};
struct Menu {
    void *vt;
    u8 pad04[0xAC];
    s32 selected, previous;
    u8 padB8[0x48];
    u8 enabled[15];
    u8 pad10F;
    bool closing, cancelled, open;
    u8 pad113;
    void *page;
    u8 pad118[0x2C];
    Dialog *dialog;
    u8 pad148[8];
    u8 moveSound[0x20], cancelSound[0x20];
    u8 pad190[0x90];
    Name n220;
    u8 pad240[0xC0];
    bool top;
    s32 index, second, pos, step, pos2, step2;
    bool twoRows;
};
struct Pad { u8 pad[4]; };

extern "C" {
extern Pad D_00699D38;
extern const char D_006F11C0[];
Name Octaword_fromText(const char *);
Item *func_002A8F60(void *, const Name &);
void func_002A8930(Item *, s32);
s32 func_0038AA78(Pad *, s32);
void func_00362178(void *);
void func_002A9084(void *, s32);
}

extern "C" void func_0052CB80(Menu *self)
{
    if (self->dialog) {
        self->dialog->vt->update(self->dialog);
        if (self->dialog->done) {
            if (self->dialog)
                self->dialog->vt->destroy(self->dialog);
            self->dialog = 0;
            Item *p = func_002A8F60(self->page, Octaword_fromText(D_006F11C0));
            if (p)
                func_002A8930(p, 1);
            p = func_002A8F60(self->page, self->n220);
            if (p)
                p->end = 10.0f;
        }
        return;
    }
    if (self->cancelled || self->closing) {
        self->closing = true;
        return;
    }
    Pad *pad = &D_00699D38;
    s32 key = func_0038AA78(pad, 2);
    s32 dir = 0;
    if (key == 4 || key == 8)
        dir = 1;
    else if (key == 3 || key == 7)
        dir = -1;
    if (self->top) {
        do {
            self->selected += dir;
            if (self->selected < 0)
                self->selected = 7;
            if (self->selected >= 8)
                self->selected = 0;
        } while (!self->enabled[self->selected]);
        self->index = self->selected;
        if (dir)
            self->step = dir;
    } else {
        do {
            self->selected += dir;
            if (self->selected < 8)
                self->selected = 14;
            if (self->selected >= 15)
                self->selected = 8;
        } while (!self->enabled[self->selected]);
        self->second = self->selected;
        if (dir)
            self->step2 = dir;
    }
    if (self->previous != self->selected) {
        if (self->previous >= 0)
            func_00362178(self->moveSound);
        self->previous = self->selected;
    }
    if (func_0038AA78(pad, 0) == 5) {
        self->open = true;
        return;
    }
    if (func_0038AA78(pad, 0) == 6) {
        self->cancelled = true;
        func_00362178(self->cancelSound);
        func_002A9084(self->page, 0);
        return;
    }
    if (func_0038AA78(pad, 0) == 1 || func_0038AA78(pad, 0) == 2) {
        if (self->top) {
            if (self->twoRows) {
                self->top = false;
                self->selected = self->second;
            }
        } else {
            self->top = true;
            self->selected = self->index;
        }
    }
}
