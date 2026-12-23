#include "common.h"

struct Name { u128 a, b; };

extern int D_006A3608, D_006A3638;
extern int D_006A37E8, D_006A37B8, D_006A3788, D_006A3A28, D_006A3938, D_006A39F8, D_006A3968, D_006A38D8;
extern int D_006A3878, D_006A3818;
extern int D_006BA018, D_006BA168, D_006BA170, D_006BA1B8, D_006BA2A0, D_006BA2A8, D_006BA2B0, D_006BA2B8;
extern char D_006BA1F0[];

struct Menu {
    void *head;
};

/* menu entry header: vtable and entry type */
struct Entry {
    int *table;
    void *type;
    Entry(int *t, void *kind) : table(t), type(kind) {}
};

struct Owner;

extern "C" {
void *entities_find_0020B130(Name *) throw();
void func_0015DB9C(Menu *) throw();
void func_0015DC24(Menu *) throw();
void func_0015DC68(Menu *, const Entry &) throw();
void func_0044E654(void *) throw();
void func_0044F1C8(void *) throw();
void func_0044F364(void *) throw();
void func_0044F434(void *) throw();
void func_0044F610(void *) throw();
void func_0044F72C(void *) throw();
void *func_0015C1E8() throw();
void func_0015C098(void *, int, int, int, int, Menu *) throw();
void func_0015C0B4(void *, char *) throw();
void func_0015C19C(void *, int) throw();
int func_00450C48(Owner *) throw();
}

struct Label : Entry {
    Label(void *kind) : Entry(&D_006A3638, kind) {}
};
struct Title : Label {
    Title(void *d) : Label(d) { table = &D_006A3878; }
    ~Title() { func_0044F1C8(this); }
};
struct Gap : Label {
    Gap() : Label(&D_006BA1B8) { table = &D_006A3818; }
    ~Gap() { func_0044F364(this); }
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
            value = *(int *)((u8 *)entities_find_0020B130(&name) + 0x58);
        }
    }
    ~ItemC() { func_0044F72C(this); }
};
struct ItemX : InlineOption {
    ItemX(Name key) : InlineOption(&D_006BA2A0, &D_006A3A28, key, false) {}
};
struct ItemY : InlineOption {
    Name unused;
    ItemY(Name key, int v) : InlineOption(&D_006BA018, &D_006A3938, key, false) { value = v; }
};
struct ItemZ : InlineOption {
    ItemZ(Name key, int v) : InlineOption(&D_006BA2A8, &D_006A39F8, key, false) { value = v; }
};
struct ItemW : InlineOption {
    ItemW(Name key, int v) : InlineOption(&D_006BA2B0, &D_006A3968, key, false) { value = v; }
};
struct ItemV : InlineOption {
    int extra;
    ItemV(Name key, int v) : InlineOption(&D_006BA2B8, &D_006A38D8, key, false) { value = v; extra = 0; }
};

struct Owner {
    u8 pad[0x10];
    Name name;
};

extern "C" void func_0044FDD8(Owner *self) {
    if (entities_find_0020B130(&self->name)) {
        Menu menu;
        Menu *m = &menu;
        register Menu *m2 asm("s2"); /* matching device: register pin */
        __asm__("" : "+r"(m)); /* matching device: m is not CSE'd with &menu */
        func_0015DB9C(m);
        func_0015DC68(m, Title(&self->name));
        func_0015DC68(m, ItemA(self->name, 0));
        func_0015DC68(m, ItemB(self->name, 0));
        func_0015DC68(m, ItemA(self->name, 1));
        func_0015DC68(m, ItemB(self->name, 1));
        if (func_00450C48(self)) {
            int i;
            func_0015DC68(m, ItemX(self->name));
            for (i = 0; i < 3; i++) {
                func_0015DC68(m, ItemY(self->name, i));
                func_0015DC68(m, ItemZ(self->name, i));
                if (i != 0) {
                    func_0015DC68(m, ItemW(self->name, i));
                }
            }
        }
        {
            ItemC c(self->name);
            m2 = &menu;
            __asm__("" : "+r"(m2)); /* matching device: &menu in a new register after the loop */
            func_0015DC68(m2, c);
        }
        if (func_00450C48(self)) {
            int v = *(int *)(*(u8 **)((u8 *)entities_find_0020B130(&self->name) + 0xE0) + 0x1D8);
            func_0015DC68(m2, ItemV(self->name, v));
        }
        func_0015DC68(m2, Gap());
        func_0015C098(func_0015C1E8(), 10, 0x14, 0xA0, 0x17C, m2);
        func_0015C0B4(func_0015C1E8(), D_006BA1F0);
        func_0015C19C(func_0015C1E8(), 0xE);
        func_0015DC24(m2);
    }
}
