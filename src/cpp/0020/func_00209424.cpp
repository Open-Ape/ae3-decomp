#include "common.h"

extern int D_006A3638, D_006A3878, D_006A5B48, D_006A5B78, D_006A3848, D_006A5B18;

struct Menu;
struct Handler;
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
int func_0015C128(void *) throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
s32 func_0015C040(void *, int, int, int, int, Menu *) throw();
void func_0015C0F0(void *) throw();
void func_0015C0B4(void *, char *) throw();
void func_0015C07C(void *, const Handler &) throw();
}

struct Toggle : Label {
    bool *flag;
    Toggle(char *d, bool *f) : Label(d) { table = &D_006A5B48; flag = f; }
};

struct Slider : Label {
    s32 *target;
    s32 min, max, step;
    Slider(char *d, s32 *t, s32 lo, s32 hi, s32 st) : Label(d) {
        table = &D_006A5B18;
        target = t;
        min = lo;
        max = hi;
        step = st;
    }
};

extern int D_006A5C10, D_006ADB30;
struct Handler {
    int *table;
    int unused;
    Handler() : table(&D_006ADB30) {}
    ~Handler() { table = &D_006A5C10; }
};

extern char D_006DFC98[], D_006DFCB8[], D_006DFCD0[], D_006DFCF0[], D_006DFD08[], D_006DFD20[], D_006DFD38[], D_006DFD50[];
extern bool D_0064793C, D_0064793D;
extern int D_00647940, D_00647934;
struct Head : Label {
    Head(char *d) : Label(d) { table = &D_006A5B78; }
};
struct Title : Label {
    Title(char *d) : Label(d) { table = &D_006A3878; }
};

extern "C" void func_00209424()
{
    Menu menu;
    /* matching device: retain the shared menu title in s3 across entry constructors. */
    register char *text asm("s3") = D_006DFC98;
    func_0015DC68(&menu, Head(D_006DFCB8));
    func_0015DC68(&menu, Head(D_006DFCD0));
    func_0015DC68(&menu, Title(text));
    func_0015DC68(&menu, Toggle(D_006DFCF0, &D_0064793C));
    func_0015DC68(&menu, Title(text));
    func_0015DC68(&menu, Slider(D_006DFD08, &D_00647940, 0x80000000, 0x7fffffff, 1));
    func_0015DC68(&menu, Head(D_006DFD20));
    func_0015DC68(&menu, Head(D_006DFD38));
    func_0015C098(func_0015C1E8(), 12, 30, 160, 240, &menu);
    func_0015C07C(func_0015C1E8(), Handler());
    func_0015C0B4(func_0015C1E8(), D_006DFD50);
    D_0064793D = true;
    D_00647934 = 0;
}
