/* matching device: -fforce-addr keeps the menu address in a saved register. */
#include "common.h"

struct Menu;
struct Entry;
struct Callback;
struct Registry;

extern "C" {
extern int D_006A3638, D_006A3878, D_006A5B78, D_006A5C10, D_006AE5B8;
extern char D_006E6DD0[];
extern bool D_00647C90;
extern Registry *D_00647C94;
/* matching device: throw() avoids exception cleanup code for the menu and its entries. */
void *_Znwj(u32) throw();
void func_0015DB9C(Menu *) throw();
void func_0015DC24(Menu *) throw();
void func_0015DC68(Menu *, const Entry &) throw();
void *func_0015C1E8() throw();
s32 func_0015C128(void *) throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
void func_0015C07C(void *, const Callback &) throw();
void func_0022D484(Registry *) throw();
}

struct Menu {
    void *head;
    Menu() { func_0015DB9C(this); }
    ~Menu() { func_0015DC24(this); }
};

/* menu entry header: vtable and entry type */
struct Entry {
    int *table;
    void *type;
    Entry() {}
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

struct Title : Entry {
    Title(void *text) : Entry(&D_006A3638, text) { table = &D_006A3878; }
    ~Title() { table = &D_006A3638; }
};

struct Choice : Entry {
    void open(void *item) { type = item; table = &D_006A5B78; }
    void close() { table = &D_006A3638; }
};

struct Callback {
    int *table;
    u8 pad[4];
    Callback() : table(&D_006AE5B8) {}
    ~Callback() { table = &D_006A5C10; }
};

struct Item {
    u8 data[0x30];
};

struct ItemList {
    Item *begin_, *end_, *limit_;
    u32 size() const { return end_ - begin_; }
    Item &operator[](u32 index) { return begin_[index]; }
};

struct Registry {
    int *table;
    ItemList items;
};

/* Opens a menu that lists every registered item. */
extern "C" void func_0022D654()
{
    Menu menu;
    func_0015DC68(&menu, Title(D_006E6DD0));

    /* matching device: hold the menu control in s2. */
    register void *control asm("s2") = func_0015C1E8();
    if (func_0015C128(control)) {
        Registry *registry = (Registry *)_Znwj(sizeof(Registry));
        func_0022D484(registry);
        D_00647C94 = registry;

        /* matching device: one entry declared here takes the stack slot below the callback. */
        Choice choice;
        for (u32 i = 0;; i++) {
            /* matching device: the closing calls sit inside the loop, which moves the loop body behind the return. */
            if (!(i < D_00647C94->items.size())) {
                /* matching device: set the first and last arguments before the constants. */
                register void *owner asm("a0") = control;
                register Menu *entries asm("t1") = &menu;
                func_0015C098(owner, 32, 32, 240, 240, entries);
                func_0015C07C(control, Callback());
                D_00647C90 = true;
                break;
            }
            choice.open(&D_00647C94->items[i]);
            func_0015DC68(&menu, choice);
            choice.close();
        }
    }
}
