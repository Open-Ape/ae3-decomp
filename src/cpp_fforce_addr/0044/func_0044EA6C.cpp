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

extern int D_006A3728;
extern char D_006BA128[], D_006BA148[];
extern char **D_006302A8;
extern int D_006302AC;

struct Title : Label {
    Title(char *d) : Label(d) { table = &D_006A3878; }
};
struct Choice : Label {
    Choice(char *d) : Label(d) { table = &D_006A3728; }
};

extern "C" void func_0044EA6C()
{
    Menu menu;
    if (D_006302AC == 0)
        func_0015DC68(&menu, Title(D_006BA128));
    for (int i = 0; i < D_006302AC; ++i)
        func_0015DC68(&menu, Choice(D_006302A8[i]));
    func_0015C098(func_0015C1E8(), 10, 20, 160, 380, &menu);
    func_0015C0B4(func_0015C1E8(), D_006BA148);
}
