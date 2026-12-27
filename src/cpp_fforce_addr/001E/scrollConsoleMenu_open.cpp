/* matching device: -fforce-addr preserves the instruction order and register allocation. */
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
void DebugMenu_setTitle(void *, char *) throw();
}

struct Toggle : Label {
    bool *const flag;
    Toggle(char *d, bool *f) : Label(d), flag(f) { table = &DebugMenuItemBool_vtable; }
};

extern bool D_0063F8E8;
extern char D_006DB698[], D_006DB690[], D_006DB6A8[], D_006DB688[], D_006DB680[], D_006DB6B0[];
struct Handle;
struct Resource { u8 pad[0x4C]; bool *flag; };
extern "C" Handle *scrollConsoles_find(const char *) throw();
extern "C" s32 SHandle_h2p(Handle *) throw();
static inline bool *setting(char *name)
{
    return ((Resource *)SHandle_h2p(scrollConsoles_find(name)))->flag;
}

/* Opens a debug menu with on/off switches for the scroll consoles: all of them, sound, se_log, trap and lua. Nobody
 * calls it. */
extern "C" void scrollConsoleMenu_open()
{
    Menu menu;
    DebugMenu_close(debugMenu_get());
    DebugMenuItems_add(&menu, Toggle(D_006DB698, &D_0063F8E8));
    DebugMenuItems_add(&menu, Toggle(D_006DB690, setting(D_006DB690)));
    DebugMenuItems_add(&menu, Toggle(D_006DB6A8, setting(D_006DB6A8)));
    DebugMenuItems_add(&menu, Toggle(D_006DB688, setting(D_006DB688)));
    DebugMenuItems_add(&menu, Toggle(D_006DB680, setting(D_006DB680)));
    Control control = *(Control *)debugMenu_get();
    DebugMenu_open(&control, 200, 20, 220, 380, &menu);
    DebugMenu_setTitle(&control, D_006DB6B0);
}
