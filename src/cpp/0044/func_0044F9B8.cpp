#include "common.h"

/* Menu entry types and their common header are inferred from the vtable stores. */
struct Name { u128 a, b; };
struct Menu { void *head; };
struct Owner {
    u8 pad[0x10];
    Name name;
};

extern int D_006A3608, D_006BA018;
extern int D_006A3998, D_006A39C8, D_006BA290;
extern char D_006BA1D0[];
/* matching device: throw() avoids exception cleanup code for temporary menu entries. */
extern "C" int func_00450C98(Owner *) throw();

struct Entry {
    int *table;
    void *type;
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

extern "C" {
void func_0015DB9C(Menu *) throw();
void func_0015DC24(Menu *) throw();
void func_0015DC68(Menu *, const Entry &) throw();
void func_0044E654(void *) throw();
void *func_0015C1E8() throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
void func_0015C0B4(void *, const char *) throw();
int func_00450C48(Owner *) throw();
}

struct FlagOption : Entry {
    Name name;
    bool flag;
    bool secondary;
    int value;

    FlagOption(int *kind, int *vt, Name key, bool on) : Entry(&D_006A3608, kind), name(key), flag(on) { table = vt; }
};

/* Restore the base vtable before running the common destructor. */
struct InlineFlagOption : FlagOption {
    InlineFlagOption(int *kind, int *vt, const Name &key, bool on) : FlagOption(kind, vt, key, on) {}
    ~InlineFlagOption() { table = &D_006A3608; func_0044E654(this); }
};

struct FlagHeader : InlineFlagOption {
    FlagHeader(Name key) : InlineFlagOption(&D_006BA290, &D_006A39C8, key, true) { secondary = false; }
};

struct Item : InlineFlagOption {
    Item(Name key, int index) : InlineFlagOption(&D_006BA018, &D_006A3998, key, true) { value = index; }
};

extern "C" void func_0044F9B8(Owner *self)
{
    if (func_00450C98(self) && func_00450C48(self)) {
        Menu menu;
        Menu *m = &menu;
        func_0015DB9C(m);
        func_0015DC68(m, FlagHeader(self->name));
        func_0015DC68(m, Item(self->name, 0));
        func_0015DC68(m, Item(self->name, 1));
        func_0015DC68(m, Item(self->name, 2));
        func_0015DC68(m, Item(self->name, 3));
        func_0015DC68(m, Item(self->name, 4));
        func_0015C098(func_0015C1E8(), 10, 20, 160, 380, m);
        func_0015C0B4(func_0015C1E8(), D_006BA1D0);
        func_0015DC24(m);
    }
}
