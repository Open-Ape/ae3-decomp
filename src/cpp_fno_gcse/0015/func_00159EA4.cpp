#include "common.h"

extern int D_006A3638, D_006A3878, D_006A5B48, D_006A5BD0, D_006A5C10;
extern char D_006CCB38[], D_006CCB68[], D_006CCB80[], D_006CCBA0[], D_006CCBB0[], D_006CCBC8[], D_006CCBF8[],
    D_006CCC10[], D_006CCC28[], D_006CCC48[], D_006CCC68[], D_006CCC80[], D_006CCC98[], D_006CCCC8[], D_006CCCD8[],
    D_006CCCE8[], D_006CCCF8[], D_006CCD28[], D_006CCD38[], D_006CCD48[], D_006CCD58[], D_006CCD68[], D_006CCD78[],
    D_006CCD88[], D_006CCD98[], D_006CCDC8[], D_006CCDE8[], D_006CCE00[], D_006CCE28[];
extern bool D_006354E2, D_006354E3, D_006354E4, D_006354E5, D_006354E6, D_006354E7, D_006354E8, D_006354E9,
    D_006354EA, D_006354EB, D_006354EC, D_006354ED, D_006354EE, D_006354EF, D_006354F0, D_006354F1, D_006354F2,
    D_006354F3, D_006354F4, D_006354F5, D_006354F6, D_006354F7, D_006354F8;
extern bool D_0072C7A8;

struct Menu;
extern "C" void func_0015DB9C(Menu *) throw();
extern "C" void func_0015DC24(Menu *) throw();
struct Menu {
    void *head;
    Menu() { func_0015DB9C(this); }
    ~Menu() { func_0015DC24(this); }
};

/* menu entry header: vtable and entry type */
struct Entry {
    int *table;
    void *type;
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

struct Handler {
    int *table;
    int unused;
    Handler() : table(&D_006A5BD0) {}
    ~Handler() { table = &D_006A5C10; }
};

extern "C" {
void func_0015DB9C(Menu *) throw();
void func_0015DC24(Menu *) throw();
void func_0015DC68(Menu *, const Entry &) throw();
void *func_0015C1E8() throw();
int func_0015C128(void *) throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
void func_0015C040(void *, int, int, int, int, Menu *) throw();
void func_0015C0B4(void *, char *) throw();
void func_0015C07C(void *, const Handler &) throw();
}

struct Label : Entry {
    Label(void *kind) : Entry(&D_006A3638, kind) {}
    ~Label() { table = &D_006A3638; }
};
struct Title : Label {
    Title(char *d) : Label(d) { table = &D_006A3878; }
};
struct Toggle : Label {
    bool *const flag;
    Toggle(char *d, bool *f) : Label(d), flag(f) {
        table = &D_006A5B48;
    }
};

#define TOGGLE(name, var) func_0015DC68(&menu, Toggle(name, &var))

extern "C" void func_00159EA4() {
    Menu menu;
    func_0015DC68(&menu, Title(D_006CCB38));
    TOGGLE(D_006CCB68, D_006354E2);
    TOGGLE(D_006CCB80, D_006354E3);
    TOGGLE(D_006CCBA0, D_006354E4);
    TOGGLE(D_006CCBB0, D_006354E5);
    func_0015DC68(&menu, Title(D_006CCBC8));
    TOGGLE(D_006CCBF8, D_006354E6);
    TOGGLE(D_006CCC10, D_006354E7);
    TOGGLE(D_006CCC28, D_006354E8);
    TOGGLE(D_006CCC48, D_006354E9);
    TOGGLE(D_006CCC68, D_006354EA);
    TOGGLE(D_006CCC80, D_006354EB);
    func_0015DC68(&menu, Title(D_006CCC98));
    TOGGLE(D_006CCCC8, D_006354EC);
    TOGGLE(D_006CCCD8, D_006354ED);
    TOGGLE(D_006CCCE8, D_006354EE);
    func_0015DC68(&menu, Title(D_006CCCF8));
    TOGGLE(D_006CCD28, D_006354EF);
    TOGGLE(D_006CCD38, D_006354F0);
    TOGGLE(D_006CCD48, D_006354F1);
    TOGGLE(D_006CCD58, D_006354F2);
    TOGGLE(D_006CCD68, D_006354F3);
    TOGGLE(D_006CCD78, D_006354F4);
    TOGGLE(D_006CCD88, D_006354F5);
    func_0015DC68(&menu, Title(D_006CCD98));
    TOGGLE(D_006CCDC8, D_006354F6);
    TOGGLE(D_006CCDE8, D_006354F7);
    TOGGLE(D_006CCE00, D_006354F8);
    if (func_0015C128(func_0015C1E8())) {
        /* matching device: reserve s4 in the save set. The output is unused. */
        register int scratch asm("s4");
        asm volatile("" : "=r"(scratch));
        func_0015C098(func_0015C1E8(), 24, 20, 300, 412, &menu);
    } else {
        func_0015C040(func_0015C1E8(), 24, 20, 300, 412, &menu);
    }
    func_0015C0B4(func_0015C1E8(), D_006CCE28);
    D_0072C7A8 = false;
    func_0015C07C(func_0015C1E8(), Handler());
}
