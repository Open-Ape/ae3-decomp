/* matching device: -fforce-addr preserves the menu address. */
#include "common.h"

extern int D_006A3638, D_006A3878, D_006A5B48, D_006A5B78, D_006A5B18;

struct Menu;

extern "C" {
s32 func_00126F94();
void func_0015DB9C(Menu *) throw();
void func_0015DC24(Menu *) throw();
}

struct Menu {
    void *head;
    Menu() { func_0015DB9C(this); }
    ~Menu() { func_0015DC24(this); }
};

/* Menu entry header: vtable and caption. */
struct Entry {
    int *table;
    const char *caption;
    Entry(int *t, const char *text) : table(t), caption(text) {}
};

struct Label : Entry {
    Label(const char *text) : Entry(&D_006A3638, text) {}
    ~Label() { table = &D_006A3638; }
};

struct Title : Label {
    Title(const char *text) : Label(text) { table = &D_006A3878; }
};

struct Choice : Label {
    Choice(const char *text) : Label(text) { table = &D_006A5B78; }
};

/* The compiler sets a derived vtable before the member initializers run. */
struct ToggleTable : Label {
    ToggleTable(const char *text) : Label(text) { table = &D_006A5B48; }
};

struct Toggle : ToggleTable {
    bool *const flag;
    Toggle(const char *text, bool *f) : ToggleTable(text), flag(f) {}
};

struct NumberTable : Label {
    NumberTable(const char *text) : Label(text) { table = &D_006A5B18; }
};

struct Number : NumberTable {
    s32 *const value;
    s32 low, high, step;
    Number(const char *text, s32 *v)
        : NumberTable(text), value(v), low(0x80000000), high(0x7FFFFFFF), step(1) {}
};

extern "C" {
void func_0015DC68(Menu *, const Entry &) throw();
void *func_0015C1E8() throw();
void func_0015C040(void *, int, int, int, int, Menu *) throw();
void func_0015C0F0(void *) throw();

extern const char D_006C62D8[], D_006C6300[], D_006C6318[], D_006C6338[];
extern const char D_006C6358[], D_006C6368[], D_006C6390[], D_006C63B8[];
extern const char D_006C63E0[], D_006C63F8[], D_006C6420[], D_006C6430[];
extern const char D_006C6440[], D_006C6460[], D_006C6470[], D_006C6490[];
extern const char D_006C64A8[], D_006C64C8[], D_006C64D8[], D_006C64F8[];
extern const char D_006C6508[], D_006C6538[], D_006C6558[];
}

/* Field widths follow func_00126680, which sets the defaults. */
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
extern "C" void func_0012673C(Settings *self, s32 page)
{
    if (func_00126F94())
        return;
    if (self->open)
        func_0015C0F0(func_0015C1E8());
    self->page = page;
    Menu menu;
    switch (page) {
    case 0:
        func_0015DC68(&menu, Title(D_006C62D8));
        func_0015DC68(&menu, Toggle(D_006C6318, &self->b8));
        func_0015DC68(&menu, Choice(D_006C6300));
        func_0015DC68(&menu, Toggle(D_006C6338, &self->b18));
        func_0015DC68(&menu, Choice(D_006C6300));
        func_0015DC68(&menu, Choice(D_006C6358));
        break;
    case 1:
        func_0015DC68(&menu, Title(D_006C62D8));
        func_0015DC68(&menu, Choice(D_006C6508));
        func_0015DC68(&menu, Number(D_006C6538, &self->iC));
        func_0015DC68(&menu, Number(D_006C6558, &self->i14));
        func_0015DC68(&menu, Choice(D_006C64F8));
        break;
    case 2:
        func_0015DC68(&menu, Title(D_006C62D8));
        func_0015DC68(&menu, Choice(D_006C6368));
        func_0015DC68(&menu, Toggle(D_006C6390, &self->b1C));
        func_0015DC68(&menu, Number(D_006C63B8, &self->i20));
        func_0015DC68(&menu, Number(D_006C63E0, &self->i24));
        func_0015DC68(&menu, Toggle(D_006C63F8, &self->b34));
        func_0015DC68(&menu, Toggle(D_006C6420, &self->b36));
        func_0015DC68(&menu, Toggle(D_006C6430, &self->b35));
        func_0015DC68(&menu, Toggle(D_006C6440, &self->b3C));
        for (s32 i = 0; i < 16; i++)
            func_0015DC68(&menu, Number(D_006C6460, &self->table[i]));
        func_0015DC68(&menu, Toggle(D_006C6470, &self->b80));
        func_0015DC68(&menu, Toggle(D_006C6420, &self->b81));
        func_0015DC68(&menu, Number(D_006C6490, &self->i84));
        func_0015DC68(&menu, Toggle(D_006C64A8, &self->b88));
        func_0015DC68(&menu, Toggle(D_006C6420, &self->b89));
        func_0015DC68(&menu, Number(D_006C64C8, &self->i8C));
        func_0015DC68(&menu, Toggle(D_006C64D8, &self->b90));
        func_0015DC68(&menu, Choice(D_006C64F8));
        break;
    }
    func_0015C040(func_0015C1E8(), 16, 32, 256, 240, &menu);
    self->open = true;
}
