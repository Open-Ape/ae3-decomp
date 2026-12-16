#include "common.h"

extern int D_006A3638, D_006A3878, D_006A5B48, D_006A5B78, D_006A3848, D_006A5B18;

struct Menu;
struct Control { u8 state; };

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
s32 func_0015C040(void *, int, int, int, int, Menu *) throw();
void func_0015C0F0(void *) throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
void func_0015C07C(void *, const struct Callback &) throw();
void func_0015C0B4(void *, char *) throw();
}

extern char D_006EF4B8[], D_006EF4C8[], D_006EF4D0[];
extern int D_006AFA38, D_006AFA08, D_006AF9F0, D_006A5C10;
extern bool D_0073FCD0;
extern "C" void func_001032FC(s32) throw();
extern "C" void func_00103310(s32) throw();

struct First : Label {
    s32 value;
    First() : Label(D_006EF4B8), value(0) {
        table = &D_006AFA38;
        func_001032FC(0);
    }
};
struct Second : Label {
    s32 value;
    Second() : Label(D_006EF4C8), value(0) {
        table = &D_006AFA08;
        func_00103310(0);
    }
};
struct Callback {
    int *table;
    u8 pad[4];
    Callback() : table(&D_006AF9F0) {}
    ~Callback() { table = &D_006A5C10; }
};

extern "C" void func_00290960()
{
    Menu menu;
    func_0015DC68(&menu, First());
    func_0015DC68(&menu, Second());
    func_0015C098(func_0015C1E8(), 10, 24, 240, 512, &menu);
    func_0015C07C(func_0015C1E8(), Callback());
    func_0015C0B4(func_0015C1E8(), D_006EF4D0);
    D_0073FCD0 = true;
}
