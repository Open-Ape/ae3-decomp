/* matching device: -fforce-addr keeps the menu address in a saved register. */
#include "common.h"

struct Menu;
struct Entry;
struct Callback;
struct Registry;

extern "C" {
extern int DebugMenuItem_vtable, DebugMenuItemTitle_vtable, DebugMenuItemChoice_vtable, DebugMenuAction_vtable, StrDemoMenuClosed_vtable;
extern char D_006E6DD0[];
extern bool D_00647C90;
extern Registry *D_00647C94;
/* matching device: throw() avoids exception cleanup code for the menu and its entries. */
void *_Znwj(u32) throw();
void _ZN14DebugMenuItemsC1Ev(Menu *) throw();
void DebugMenuItems_destruct(Menu *) throw();
void DebugMenuItems_add(Menu *, const Entry &) throw();
void *debugMenu_get() throw();
s32 DebugMenu_isOpen(void *) throw();
void DebugMenu_push(void *, int, int, int, int, Menu *) throw();
void DebugMenu_onWindowClose(void *, const Callback &) throw();
void StrDemoLauncherCollector_construct(Registry *) throw();
}

struct Menu {
    void *head;
    Menu() { _ZN14DebugMenuItemsC1Ev(this); }
    ~Menu() { DebugMenuItems_destruct(this); }
};

/* menu entry header: vtable and entry type */
struct Entry {
    int *table;
    void *type;
    Entry() {}
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

struct Title : Entry {
    Title(void *text) : Entry(&DebugMenuItem_vtable, text) { table = &DebugMenuItemTitle_vtable; }
    ~Title() { table = &DebugMenuItem_vtable; }
};

struct Choice : Entry {
    void open(void *item) { type = item; table = &DebugMenuItemChoice_vtable; }
    void close() { table = &DebugMenuItem_vtable; }
};

struct Callback {
    int *table;
    u8 pad[4];
    Callback() : table(&StrDemoMenuClosed_vtable) {}
    ~Callback() { table = &DebugMenuAction_vtable; }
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
extern "C" void strDemoMenu_open()
{
    Menu menu;
    DebugMenuItems_add(&menu, Title(D_006E6DD0));

    /* matching device: hold the menu control in s2. */
    register void *control asm("s2") = debugMenu_get();
    if (DebugMenu_isOpen(control)) {
        Registry *registry = (Registry *)_Znwj(sizeof(Registry));
        StrDemoLauncherCollector_construct(registry);
        D_00647C94 = registry;

        /* matching device: one entry declared here takes the stack slot below the callback. */
        Choice choice;
        for (u32 i = 0;; i++) {
            /* matching device: the closing calls sit inside the loop, which moves the loop body behind the return. */
            if (!(i < D_00647C94->items.size())) {
                /* matching device: set the first and last arguments before the constants. */
                register void *owner asm("a0") = control;
                register Menu *entries asm("t1") = &menu;
                DebugMenu_push(owner, 32, 32, 240, 240, entries);
                DebugMenu_onWindowClose(control, Callback());
                D_00647C90 = true;
                break;
            }
            choice.open(&D_00647C94->items[i]);
            DebugMenuItems_add(&menu, choice);
            choice.close();
        }
    }
}
