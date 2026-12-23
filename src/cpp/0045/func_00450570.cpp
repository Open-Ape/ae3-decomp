#include "common.h"

struct Name { u128 a, b; };

extern int D_006A3608, D_006A3638;
extern int D_006A37E8, D_006A37B8, D_006A3788, D_006A3A58, D_006A3878;
extern int D_006BA018, D_006BA168, D_006BA170;
extern char D_006BA2D0[];

struct Entry;
struct Menu;
extern "C" {
void func_0015DB9C(Menu *) throw();
void func_0015DC24(Menu *) throw();
void func_0015DC68(Menu *, const Entry &) throw();
}

/* list of menu entries */
struct Menu {
    void *head;
    Menu() { func_0015DB9C(this); }
    void Add(const Entry &e) { func_0015DC68(this, e); }
};

/* menu entry header: vtable and entry type */
struct Entry {
    int *table;
    void *type;
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

struct Owner;
struct Actor;
struct ActorTable {
    u8 pad[0x3C];
    int *(*choice)(Actor *, int);
};
struct Actor {
    ActorTable *table;
    u8 pad[0x54];
    int state;
};

extern "C" {
Actor *entities_find_0020B130(Name *) throw();
void func_0044E654(void *) throw();
void func_0044F1C8(void *) throw();
void func_0044F434(void *) throw();
void func_0044F610(void *) throw();
void func_0044F72C(void *) throw();
void *func_0015C1E8() throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
void func_0015C0B4(void *, char *) throw();
}

struct Label : Entry {
    Label(void *kind) : Entry(&D_006A3638, kind) {}
};
struct Title : Label {
    Title(void *d) : Label(d) { table = &D_006A3878; }
    ~Title() { func_0044F1C8(this); }
};

struct Option : Entry {
    Name name;
    bool flag;
    int value;

    Option(int *kind, int *vt, Name key, bool on) : Entry(&D_006A3638, kind), name(key), flag(on) {
        table = &D_006A3608;
        table = vt;
    }
};
/* entries with an inline destructor: out-of-line base destructor func_0044E654 */
struct InlineOption : Option {
    InlineOption(int *kind, int *vt, const Name &key, bool on) : Option(kind, vt, key, on) {}
    ~InlineOption() { table = &D_006A3608; func_0044E654(this); }
};

struct ItemA : Option {
    ItemA(Name key, int v) : Option(&D_006BA018, &D_006A37E8, key, false) { value = v; }
    ~ItemA() { func_0044F434(this); }
};
struct ItemB : Option {
    ItemB(Name key, int v) : Option(&D_006BA168, &D_006A37B8, key, false) { value = v; }
    ~ItemB() { func_0044F610(this); }
};
struct ItemC : Option {
    ItemC(Name key) : Option(&D_006BA170, &D_006A3788, key, true) {
        value = 0;
        if (entities_find_0020B130(&name)) {
            value = entities_find_0020B130(&name)->state;
        }
    }
    ~ItemC() { func_0044F72C(this); }
};
struct Choice : InlineOption {
    Choice(Name key, int *kind, int v) : InlineOption(kind, &D_006A3A58, key, true) { value = v; }
};

struct Owner {
    u8 pad[0x10];
    Name name;
};

static inline int *GetChoice(Name *n, int i)
{
    Actor *a = entities_find_0020B130(n);
    return a->table->choice(a, i);
}

extern "C" void func_00450570(Owner *self)
{
    if (entities_find_0020B130(&self->name)) {
        Menu menu;
        menu.Add(Title(&self->name));
        menu.Add(ItemA(self->name, 0));
        menu.Add(ItemB(self->name, 0));
        menu.Add(ItemA(self->name, 1));
        menu.Add(ItemB(self->name, 1));
        int i = 0;
        while (GetChoice(&self->name, i)) {
            menu.Add(Choice(self->name, GetChoice(&self->name, i), i));
            i++;
        }
        Menu *last;
        {
            ItemC state(self->name);
            last = &menu;
            last->Add(state);
        }
        func_0015C098(func_0015C1E8(), 10, 0x14, 0xA0, 0x17C, last);
        func_0015C0B4(func_0015C1E8(), D_006BA2D0);
        func_0015DC24(last);
    }
}
