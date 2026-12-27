/* matching device: -fforce-addr preserves the menu address. */
#include "common.h"

extern int DebugMenuItem_vtable, DebugMenuItemTitle_vtable, DebugMenuItemBool_vtable, DebugMenuItemChoice_vtable, DebugMenuItemInt_vtable;

struct Menu;

extern "C" {
s32 CinemaDebug_isLocked();
void _ZN14DebugMenuItemsC1Ev(Menu *) throw();
void DebugMenuItems_destruct(Menu *) throw();
}

struct Menu {
    void *head;
    Menu() { _ZN14DebugMenuItemsC1Ev(this); }
    ~Menu() { DebugMenuItems_destruct(this); }
};

/* Menu entry header: vtable and caption. */
struct Entry {
    int *table;
    const char *caption;
    Entry(int *t, const char *text) : table(t), caption(text) {}
};

struct Label : Entry {
    Label(const char *text) : Entry(&DebugMenuItem_vtable, text) {}
    ~Label() { table = &DebugMenuItem_vtable; }
};

struct Title : Label {
    Title(const char *text) : Label(text) { table = &DebugMenuItemTitle_vtable; }
};

struct Choice : Label {
    Choice(const char *text) : Label(text) { table = &DebugMenuItemChoice_vtable; }
};

/* The compiler sets a derived vtable before the member initializers run. */
struct ToggleTable : Label {
    ToggleTable(const char *text) : Label(text) { table = &DebugMenuItemBool_vtable; }
};

struct Toggle : ToggleTable {
    bool *const flag;
    Toggle(const char *text, bool *f) : ToggleTable(text), flag(f) {}
};

struct NumberTable : Label {
    NumberTable(const char *text) : Label(text) { table = &DebugMenuItemInt_vtable; }
};

struct Number : NumberTable {
    s32 *const value;
    s32 low, high, step;
    Number(const char *text, s32 *v)
        : NumberTable(text), value(v), low(0x80000000), high(0x7FFFFFFF), step(1) {}
};

extern "C" {
void DebugMenuItems_add(Menu *, const Entry &) throw();
void *debugMenu_get() throw();
void DebugMenu_open(void *, int, int, int, int, Menu *) throw();
void DebugMenu_close(void *) throw();

extern const char D_006C62D8[], D_006C6300[], D_006C6318[], D_006C6338[];
extern const char D_006C6358[], D_006C6368[], D_006C6390[], D_006C63B8[];
extern const char D_006C63E0[], D_006C63F8[], D_006C6420[], D_006C6430[];
extern const char D_006C6440[], D_006C6460[], D_006C6470[], D_006C6490[];
extern const char D_006C64A8[], D_006C64C8[], D_006C64D8[], D_006C64F8[];
extern const char D_006C6508[], D_006C6538[], D_006C6558[];
}

/* Field widths follow CinemaDebug_reset, which sets the defaults. */
struct Settings {
    bool open;
    s32 page;
    bool b8;
    s32 iC;
    bool b10, b11;
    s32 i14;
    bool b18;
    u8 pad19[3];
    bool b1C;
    s32 i20, i24, i28;
    bool b2C;
    s32 i30;
    bool b34, b35, b36;
    s32 i38;
    bool b3C;
    s32 table[16];
    bool b80, b81;
    s32 i84;
    bool b88, b89;
    s32 i8C;
    bool b90;
};

/* Builds one of the three settings pages. */
extern "C" void CinemaDebug_openPage(Settings *self, s32 page)
{
    if (CinemaDebug_isLocked())
        return;
    if (self->open)
        DebugMenu_close(debugMenu_get());
    self->page = page;
    Menu menu;
    switch (page) {
    case 0:
        DebugMenuItems_add(&menu, Title(D_006C62D8));
        DebugMenuItems_add(&menu, Toggle(D_006C6318, &self->b8));
        DebugMenuItems_add(&menu, Choice(D_006C6300));
        DebugMenuItems_add(&menu, Toggle(D_006C6338, &self->b18));
        DebugMenuItems_add(&menu, Choice(D_006C6300));
        DebugMenuItems_add(&menu, Choice(D_006C6358));
        break;
    case 1:
        DebugMenuItems_add(&menu, Title(D_006C62D8));
        DebugMenuItems_add(&menu, Choice(D_006C6508));
        DebugMenuItems_add(&menu, Number(D_006C6538, &self->iC));
        DebugMenuItems_add(&menu, Number(D_006C6558, &self->i14));
        DebugMenuItems_add(&menu, Choice(D_006C64F8));
        break;
    case 2:
        DebugMenuItems_add(&menu, Title(D_006C62D8));
        DebugMenuItems_add(&menu, Choice(D_006C6368));
        DebugMenuItems_add(&menu, Toggle(D_006C6390, &self->b1C));
        DebugMenuItems_add(&menu, Number(D_006C63B8, &self->i20));
        DebugMenuItems_add(&menu, Number(D_006C63E0, &self->i24));
        DebugMenuItems_add(&menu, Toggle(D_006C63F8, &self->b34));
        DebugMenuItems_add(&menu, Toggle(D_006C6420, &self->b36));
        DebugMenuItems_add(&menu, Toggle(D_006C6430, &self->b35));
        DebugMenuItems_add(&menu, Toggle(D_006C6440, &self->b3C));
        for (s32 i = 0; i < 16; i++)
            DebugMenuItems_add(&menu, Number(D_006C6460, &self->table[i]));
        DebugMenuItems_add(&menu, Toggle(D_006C6470, &self->b80));
        DebugMenuItems_add(&menu, Toggle(D_006C6420, &self->b81));
        DebugMenuItems_add(&menu, Number(D_006C6490, &self->i84));
        DebugMenuItems_add(&menu, Toggle(D_006C64A8, &self->b88));
        DebugMenuItems_add(&menu, Toggle(D_006C6420, &self->b89));
        DebugMenuItems_add(&menu, Number(D_006C64C8, &self->i8C));
        DebugMenuItems_add(&menu, Toggle(D_006C64D8, &self->b90));
        DebugMenuItems_add(&menu, Choice(D_006C64F8));
        break;
    }
    DebugMenu_open(debugMenu_get(), 16, 32, 256, 240, &menu);
    self->open = true;
}
