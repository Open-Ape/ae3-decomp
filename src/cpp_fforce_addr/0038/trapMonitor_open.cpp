/* matching device: -fforce-addr to reproduce register allocation and scheduling */
#include "common.h"

extern int DebugMenuItem_vtable, DebugMenuItemTitle_vtable, DebugMenuItemBool_vtable, DebugMenuItemChoice_vtable, DebugMenuItemFloat_vtable, DebugMenuItemInt_vtable;

struct Menu;
struct Control { u8 state; };

extern "C" void _ZN14DebugMenuItemsC1Ev(Menu *) throw();
extern "C" void DebugMenuItems_destruct(Menu *) throw();
struct Menu {
    void *head;
    Menu() { _ZN14DebugMenuItemsC1Ev(this); }
    ~Menu() { DebugMenuItems_destruct(this); }
};

struct Entry {
    int *table;
    void *type;
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

struct Label : Entry {
    Label(void *kind) : Entry(&DebugMenuItem_vtable, kind) {}
    ~Label() { table = &DebugMenuItem_vtable; }
};

extern "C" {
void DebugMenuItems_add(Menu *, const Entry &) throw();
void *debugMenu_get() throw();
s32 DebugMenu_open(void *, int, int, int, int, Menu *) throw();
void DebugMenu_close(void *) throw();
void DebugMenu_push(void *, int, int, int, int, Menu *) throw();
void DebugMenu_onWindowClose(void *, const void *) throw();
void DebugMenu_setTitle(void *, char *) throw();
}

struct Toggle : Label {
    bool *const flag;
    Toggle(char *d, bool *f) : Label(d), flag(f) { table = &DebugMenuItemBool_vtable; }
};

extern bool D_006999F7, D_006999F4, D_006999F5;
extern char D_0071C670[], D_0071C680[], D_0071C690[], D_0071C698[];

/* Opens a debug menu for the traps with three on/off switches; two of them switch the consoles lua and trap. Nobody
 * calls it. */
extern "C" void trapMonitor_open()
{
    /* matching device: preserve the table address across menu setup */
    register int *vt asm("s1") = &DebugMenuItem_vtable;
    asm("" : "+r"(vt));
    Menu menu;
    DebugMenu_close(debugMenu_get());
    DebugMenuItems_add(&menu, Toggle(D_0071C670, &D_006999F7));
    DebugMenuItems_add(&menu, Toggle(D_0071C680, &D_006999F4));
    DebugMenuItems_add(&menu, Toggle(D_0071C690, &D_006999F5));
    Control control = *(Control *)debugMenu_get();
    DebugMenu_open(&control, 10, 20, 480, 380, &menu);
    DebugMenu_setTitle(&control, D_0071C698);
}
