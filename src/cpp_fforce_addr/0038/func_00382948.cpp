/* matching device: -fforce-addr to reproduce register allocation and scheduling */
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

struct Toggle : Label {
    bool *const flag;
    Toggle(char *d, bool *f) : Label(d), flag(f) { table = &D_006A5B48; }
};

extern bool D_006999F7, D_006999F4, D_006999F5;
extern char D_0071C670[], D_0071C680[], D_0071C690[], D_0071C698[];

extern "C" void func_00382948()
{
    /* matching device: preserve the table address across menu setup */
    register int *vt asm("s1") = &D_006A3638;
    asm("" : "+r"(vt));
    Menu menu;
    func_0015C0F0(func_0015C1E8());
    func_0015DC68(&menu, Toggle(D_0071C670, &D_006999F7));
    func_0015DC68(&menu, Toggle(D_0071C680, &D_006999F4));
    func_0015DC68(&menu, Toggle(D_0071C690, &D_006999F5));
    Control control = *(Control *)func_0015C1E8();
    func_0015C040(&control, 10, 20, 480, 380, &menu);
    func_0015C0B4(&control, D_0071C698);
}
