#include "common.h"

/* The entry types and control byte are inferred from the menu calls and table stores. */
extern int D_006A3638, D_006A5B18;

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
    Label(void *kind, int *v) : Entry(&D_006A3638, kind) { table = v; }
    ~Label() { table = &D_006A3638; }
};

extern "C" {
void func_0015DC68(Menu *, const Entry &) throw();
void *func_0015C1E8() throw();
s32 func_0015C040(void *, int, int, int, int, Menu *) throw();
void func_0015C0F0(void *) throw();
}

struct Slider : Label {
    s32 *const target;
    s32 min, max, step;
    Slider(char *d, s32 *t, s32 lo, s32 hi, s32 st, int *vt) : Label(d, vt), target(t) {
        min = lo;
        max = hi;
        step = st;
    }
};

extern char D_006DBE28[], D_006DBE38[], D_006DBE48[], D_006DBE50[], D_006DBE58[], D_006DBE70[];
extern int D_0073A0E4[], D_006AD618;
extern char *D_0063F940[];

struct Head : Label {
    Head(char *d) : Label(d) { table = &D_006AD618; }
};

extern "C" void func_001EA3B0()
{
    func_0015C0F0(func_0015C1E8());
    Menu menu;
    int *vt = &D_006A5B18;
    s32 *base = D_0073A0E4;
    Menu *m = &menu;
    func_0015DC68(m, Slider(D_006DBE28, &base[0], 0, 0x7fffffff, 1, vt));
    func_0015DC68(m, Slider(D_006DBE38, &base[32], 0, 0x7fffffff, 1, vt));
    func_0015DC68(m, Slider(D_006DBE48, &base[8], 0, 0x7fffffff, 1, vt));
    func_0015DC68(m, Slider(D_006DBE50, &base[16], 0, 0x7fffffff, 1, vt));
    func_0015DC68(m, Slider(D_006DBE58, &base[24], 0, 0x7fffffff, 1, vt));
    func_0015DC68(m, Slider(D_006DBE70, &base[40], 0, 0x7fffffff, 1, vt));
    for (unsigned i = 0; i < 10; i++)
        func_0015DC68(m, Head(D_0063F940[i]));
    Control control = { *(u8 *)func_0015C1E8() };
    func_0015C040(&control, 30, 30, 200, 200, m);
}
