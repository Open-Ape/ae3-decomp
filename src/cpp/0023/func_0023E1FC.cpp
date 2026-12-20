#include "common.h"

extern int D_006A3638, D_006A5B48, D_006A3848;

/* Inferred from the table stores and the temporary objects passed to func_0015DC68. */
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
    void *text;
    Entry(int *t, void *kind) : table(t), text(kind) {}
};

struct Label : Entry {
    Label(void *kind) : Entry(&D_006A3638, kind) {}
    Label(int *t, void *kind) : Entry(t, kind) {}
    ~Label() { table = &D_006A3638; }
};

extern "C" {
void func_0015DC68(Menu *, const Entry &) throw();
void *func_0015C1E8() throw();
s32 func_0015C040(void *, int, int, int, int, Menu *) throw();
}

struct Slider : Label {
    f32 *const target;
    f32 min, max, step;
    Slider(char *d, f32 *t) : Label(d), target(t) {
        table = &D_006A3848;
        min = 0.1f;
        max = 100.0f;
        step = 0.1f;
        /* matching device: write the table before the target of the first slider. */
        asm("" : "+m"(table));
    }
    Slider(char *d, f32 *t, f32 lo, f32 hi, f32 st) : Label(&D_006A3848, d), target(t) {
        min = lo;
        max = hi;
        step = st;
    }
};

struct Toggle : Label {
    bool *const flag;
    Toggle(char *d, bool *f) : Label(d), flag(f) { table = &D_006A5B48; }
};

extern char D_006EA310[], D_006EA318[], D_006EA320[], D_006EA330[], D_006EA340[], D_006EA350[], D_006EA360[];
extern bool D_0073B98C;
extern float D_0073B9A4;

extern "C" void func_0023E1FC()
{
    D_0073B98C = true;
    Menu menu;
    /* The six floats initialized in func_0023ECE8 precede the toggle byte. */
    u32 base = (u32)&D_0073B9A4;
    func_0015DC68(&menu, Slider(D_006EA310, (f32 *)base));
    func_0015DC68(&menu, Slider(D_006EA318, (f32 *)(base - 8), 10.0f, 1000.0f, 1.0f));
    func_0015DC68(&menu, Slider(D_006EA320, (f32 *)(base - 20), 0.0f, 1.0f, 0.01f));
    func_0015DC68(&menu, Slider(D_006EA330, (f32 *)(base - 16), -1.0f, 1.0f, 0.1f));
    func_0015DC68(&menu, Slider(D_006EA340, (f32 *)(base - 12), 0.0f, 1.0f, 0.01f));
    /* matching device: constrain the lifetime of base. */
    __asm__("" : "+r"(base));
    func_0015DC68(&menu, Slider(D_006EA350, (f32 *)(base - 4), 0.0f, 100.0f, 0.1f));
    func_0015DC68(&menu, Toggle(D_006EA360, (bool *)(base + 4)));
    func_0015C040(func_0015C1E8(), 10, 10, 160, 400, &menu);
}
