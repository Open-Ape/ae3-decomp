/* matching device: -fforce-addr to preserve the menu address */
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
void func_0015C07C(void *, const void *) throw();
void func_0015C0B4(void *, char *) throw();
}

struct Choice : Label {
    Choice(void *kind) : Label(kind) { table = &D_006A5B78; }
};

extern int D_00647934;
extern char D_006DFC70[], D_0073B3C8[];
extern "C" {
s32 func_0020BA78() throw();
s32 func_0020BAAC(s32) throw();
int func_0020BA94() throw();
s32 func_0020BB7C(void *) throw();
s32 func_0015C19C(void *, s32) throw();
int sprintf(char *, const char *, ...) throw();
}

extern "C" void func_00208F94()
{
    D_00647934 = 1;
    Menu menu;
    int count = func_0020BA78();
    for (int i = 0; i < count; ++i) {
        char *entry = (char *)func_0020BAAC(i);
        if (entry)
            func_0015DC68(&menu, Choice(entry + 0x10));
    }
    char title[64];
    sprintf(title, D_006DFC70, count);
    func_0015C098(func_0015C1E8(), 16, 36, 200, 280, &menu);
    func_0015C07C(func_0015C1E8(), D_0073B3C8);
    func_0015C0B4(func_0015C1E8(), title);
    if (count > 0) {
        s32 i = func_0020BB7C((char *)func_0020BA94() + 0x10);
        func_0015C19C(func_0015C1E8(), i);
    }
}
