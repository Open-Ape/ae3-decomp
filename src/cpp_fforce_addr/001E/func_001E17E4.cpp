/* matching device: -fforce-addr preserves the instruction order and register allocation. */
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
void func_0015C0B4(void *, char *) throw();
}

struct Toggle : Label {
    bool *const flag;
    Toggle(char *d, bool *f) : Label(d), flag(f) { table = &D_006A5B48; }
};

extern bool D_0063F8E8;
extern char D_006DB698[], D_006DB690[], D_006DB6A8[], D_006DB688[], D_006DB680[], D_006DB6B0[];
struct Handle;
struct Resource { u8 pad[0x4C]; bool *flag; };
extern "C" Handle *func_001E11E8(const char *) throw();
extern "C" s32 func_003704E8(Handle *) throw();
static inline bool *setting(char *name)
{
    return ((Resource *)func_003704E8(func_001E11E8(name)))->flag;
}

extern "C" void func_001E17E4()
{
    Menu menu;
    func_0015C0F0(func_0015C1E8());
    func_0015DC68(&menu, Toggle(D_006DB698, &D_0063F8E8));
    func_0015DC68(&menu, Toggle(D_006DB690, setting(D_006DB690)));
    func_0015DC68(&menu, Toggle(D_006DB6A8, setting(D_006DB6A8)));
    func_0015DC68(&menu, Toggle(D_006DB688, setting(D_006DB688)));
    func_0015DC68(&menu, Toggle(D_006DB680, setting(D_006DB680)));
    Control control = *(Control *)func_0015C1E8();
    func_0015C040(&control, 200, 20, 220, 380, &menu);
    func_0015C0B4(&control, D_006DB6B0);
}
