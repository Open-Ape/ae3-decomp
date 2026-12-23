#include "common.h"

struct Name { u128 a, b; };

extern int D_006A3608, D_006A3638;
extern int D_006A37E8, D_006A37B8, D_006A3788, D_006A3698, D_006A3668, D_006A3758, D_006A36F8, D_006A36C8;
extern int D_006A3878, D_006A3818;
extern int D_006BA018, D_006BA168, D_006BA170, D_006BA178, D_006BA198, D_006BA1B8, D_006BA1D0, D_006BA1F0, D_006BA208;
extern char D_006BA228[];

struct Menu {
    void *head;
};

/* menu entry header: vtable and entry type */
struct Entry {
    int *table;
    void *type;
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

extern "C" {
void *entities_find_0020B130(Name *) throw();
void func_0015DB9C(Menu *) throw();
void func_0015DC24(Menu *) throw();
void func_0015DC68(Menu *, const Entry &) throw();
void func_0044E654(void *) throw();
void *func_0015C1E8() throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
void func_0015C0B4(void *, char *) throw();
void func_0015C19C(void *, int) throw();
}

struct Label : Entry {
    Label(void *kind) : Entry(&D_006A3638, kind) {}
    ~Label() { table = &D_006A3638; }
};
struct Title : Label {
    Title(void *d) : Label(d) { table = &D_006A3878; }
};
struct Gap : Label {
    Gap() : Label(&D_006BA1B8) { table = &D_006A3818; }
};

struct Option : Entry {
    Name name;
    bool flag;
    int value;

    Option(int *kind, int *vt, Name key, bool on) : Entry(&D_006A3638, kind), name(key), flag(on) {
        table = &D_006A3608;
        table = vt;
    }
    /* out-of-line base destructor func_0044E654 */
    ~Option() { table = &D_006A3608; func_0044E654(this); }
};
struct ItemA : Option {
    ItemA(Name key, int v) : Option(&D_006BA018, &D_006A37E8, key, false) { value = v; }
};
struct ItemB : Option {
    ItemB(Name key, int v) : Option(&D_006BA168, &D_006A37B8, key, false) { value = v; }
};
struct ItemC : Option {
    ItemC(Name key) : Option(&D_006BA170, &D_006A3788, key, true) {
        value = 0;
        if (entities_find_0020B130(&name)) {
            value = *(int *)((u8 *)entities_find_0020B130(&name) + 0x58);
        }
    }
};
struct ItemD : Option {
    ItemD(Name key) : Option(&D_006BA178, &D_006A3698, key, true) {}
};
struct ItemE : Option {
    ItemE(Name key) : Option(&D_006BA198, &D_006A3668, key, true) {}
};
struct ItemF : Option {
    ItemF(Name key) : Option(&D_006BA1D0, &D_006A3758, key, true) {}
};
struct ItemG : Option {
    ItemG(Name key) : Option(&D_006BA1F0, &D_006A36F8, key, true) {}
};
struct ItemH : Option {
    ItemH(Name key) : Option(&D_006BA208, &D_006A36C8, key, true) {}
};

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Owner {
    u8 pad[0x10];
    Name name;
};

extern "C" void func_0044EC10(Owner *self) {
    if (entities_find_0020B130(&self->name)) {
        Menu menu;
        Menu *m = &menu;
        func_0015DB9C(m);
        func_0015DC68(m, Title(&self->name));
        func_0015DC68(m, ItemA(self->name, 0));
        func_0015DC68(m, ItemB(self->name, 0));
        func_0015DC68(m, ItemA(self->name, 1));
        func_0015DC68(m, ItemB(self->name, 1));
        {
            /* matching device: the item address lives in a register across the add */
            union { u128 align; u8 raw[sizeof(ItemC)]; } buf;
            ItemC *p = new (&buf) ItemC(self->name);
            __asm__("" : "+r"(p));
            func_0015DC68(m, *p);
            ((ItemC *)&buf)->table = &D_006A3608; /* the inline destructor, split */
            func_0044E654(p);
        }
        func_0015DC68(m, ItemD(self->name));
        func_0015DC68(m, ItemE(self->name));
        func_0015DC68(m, Gap());
        func_0015DC68(m, ItemF(self->name));
        func_0015DC68(m, ItemG(self->name));
        func_0015DC68(m, ItemH(self->name));
        func_0015C098(func_0015C1E8(), 10, 0x14, 0xA0, 0x17C, m);
        func_0015C0B4(func_0015C1E8(), D_006BA228);
        func_0015C19C(func_0015C1E8(), 5);
        func_0015DC24(m);
    }
}
