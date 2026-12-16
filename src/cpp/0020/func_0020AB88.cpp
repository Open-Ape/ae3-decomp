#include "common.h"

extern int D_006A3638;

struct Menu;

extern "C" void func_0015DB9C(Menu *) throw();
extern "C" void func_0015DC24(Menu *) throw();
struct Menu {
    void *head;
    Menu() { func_0015DB9C(this); }
    ~Menu() { func_0015DC24(this); }
};

struct Entry {
    int *table;
    void *type;
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

struct Label : Entry {
    Label(void *kind) : Entry(&D_006A3638, kind) {}
    ~Label() { table = &D_006A3638; }
};

extern "C" {
void func_0015DC68(Menu *, const Entry &) throw();
void *func_0015C1E8() throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
void func_0015C07C(void *, const struct Callback &) throw();
void func_0015C0B4(void *, char *) throw();
}

extern char D_006E0008[], D_006E0020[], D_006E0030[];
extern int D_006ADD48, D_006ADD18, D_006ADD00, D_006A5C10;
extern bool D_00647990;

struct First : Label {
    First() : Label(D_006E0008) {
        table = &D_006ADD48;
    }
};
struct Second : Label {
    Second() : Label(D_006E0020) {
        table = &D_006ADD18;
    }
};
struct Callback {
    int *table;
    u8 pad[4];
    Callback() : table(&D_006ADD00) {}
    ~Callback() { table = &D_006A5C10; }
};

extern "C" void func_0020AB88()
{
    Menu menu;
    func_0015DC68(&menu, First());
    func_0015DC68(&menu, Second());
    func_0015C098(func_0015C1E8(), 24, 48, 220, 200, &menu);
    func_0015C07C(func_0015C1E8(), Callback());
    func_0015C0B4(func_0015C1E8(), D_006E0030);
    D_00647990 = true;
}
