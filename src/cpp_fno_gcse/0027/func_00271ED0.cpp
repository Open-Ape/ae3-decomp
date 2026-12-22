/* Builds the debug menu with seven sliders and hands it to the window. */
/* matching device: the folder disables GCSE, which would otherwise merge the menu temporaries. */
#include "common.h"

extern int D_006A3638, D_006A3848, D_006A5C10, D_006AF5F8;
extern char D_006ED658[], D_006ED670[], D_006ED688[], D_006ED698[], D_006ED6B0[], D_006ED6C8[], D_006ED6E0[];
extern f32 D_00649D20, D_00649D24, D_00649D28, D_00649D2C, D_00649D30, D_00649D34, D_00649D38;
extern bool D_0072D480;

struct Menu;
struct Entry;
struct Handler;

extern "C" {
void func_0015DB9C(Menu *) throw();
void func_0015DC24(Menu *) throw();
void func_0015DC68(Menu *, const Entry &) throw();
void *func_0015C1E8() throw();
int func_0015C128(void *) throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
s32 func_0015C040(void *, int, int, int, int, Menu *) throw();
void func_0015C07C(void *, const Handler &) throw();
}

struct Menu {
    void *head;
    Menu() { func_0015DB9C(this); }
    ~Menu() { func_0015DC24(this); }
};

/* menu entry header: vtable and label text */
struct Entry {
    int *table;
    void *type;
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

struct Label : Entry {
    Label(void *kind) : Entry(&D_006A3638, kind) {}
    ~Label() { table = &D_006A3638; }
};

struct Slider : Label {
    f32 *const target;
    f32 min, max, step;
    Slider(char *d, f32 *t, f32 lo, f32 hi, f32 st) : Label(d), target(t) {
        table = &D_006A3848;
        min = lo;
        max = hi;
        step = st;
    }
};

struct Handler {
    int *table;
    int unused;
    Handler() : table(&D_006AF5F8) {}
    ~Handler() { table = &D_006A5C10; }
};

/* matching device: marks the argument register as used up after the last call. It adds no code; it lengthens the
   live range of the base-class table address by one instruction, so the slider table address gets s0. */
static inline void endOfEntries() { asm("" : : : "$4"); }

extern "C" void func_00271ED0()
{
    Menu menu;
    func_0015DC68(&menu, Slider(D_006ED658, &D_00649D20, 0.0f, 2000.0f, 10.0f));
    func_0015DC68(&menu, Slider(D_006ED670, &D_00649D24, 0.0f, 2000.0f, 10.0f));
    func_0015DC68(&menu, Slider(D_006ED688, &D_00649D28, 0.0f, 10.0f, 0.02f));
    func_0015DC68(&menu, Slider(D_006ED698, &D_00649D2C, 0.0f, 2000.0f, 10.0f));
    func_0015DC68(&menu, Slider(D_006ED6B0, &D_00649D30, 0.0f, 2000.0f, 10.0f));
    func_0015DC68(&menu, Slider(D_006ED6C8, &D_00649D34, 0.0f, 10.0f, 0.02f));
    func_0015DC68(&menu, Slider(D_006ED6E0, &D_00649D38, 0.0f, 10.0f, 0.02f)), endOfEntries();
    if (func_0015C128(func_0015C1E8()))
        func_0015C098(func_0015C1E8(), 10, 10, 200, 400, &menu);
    else
        func_0015C040(func_0015C1E8(), 10, 10, 200, 400, &menu);
    D_0072D480 = false;
    func_0015C07C(func_0015C1E8(), Handler());
}
