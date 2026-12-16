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

struct Record {
    u8 pad[0x70];
    char label[0x90];
};
struct Records { Record *begin, *end; };
extern Records D_00697060;
extern bool D_00697078;
extern char D_00709918[];
extern "C" void func_0032242C() throw();

extern "C" void func_00322C28(void *callback)
{
    Menu menu;
    func_0015DC68(&menu, Choice(D_00709918));
    int count = D_00697060.end - D_00697060.begin;
    for (int i = 0; i < count; ++i)
        func_0015DC68(&menu, Choice(D_00697060.begin[i].label));
    func_0015C098(func_0015C1E8(), 24, 44, 200, 280, &menu);
    func_0015C07C(func_0015C1E8(), callback);
    D_00697078 = true;
    func_0032242C();
}
