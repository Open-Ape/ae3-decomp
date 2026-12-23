#include "common.h"

/* Menu entry types and their common header are inferred from the vtable stores. */
struct Name { u128 a, b; };
struct Menu { void *head; };
struct Owner {
    u8 pad[0x10];
    Name name;
};

extern int D_006A3608, D_006BA018;
extern int D_006A3A28, D_006A39F8, D_006A3938, D_006A3908, D_006A38D8;
extern int D_006BA2A0, D_006BA2A8, D_006BA2B8;
extern char D_006BA198[];
/* matching device: throw() avoids exception cleanup code for temporary menu entries. */
extern "C" void *entities_find_0020B130(Name *) throw();
extern "C" int func_0010F778(void *, int) throw();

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

struct Option : Entry {
    Name name;
    bool flag;
    int value;

    Option(int *kind, int *vt, Name key, bool on) : Entry(&D_006A3608, kind), name(key), flag(on) { table = vt; }
};

/* Restore the base vtable before running the common destructor. */
struct InlineOption : Option {
    InlineOption(int *kind, int *vt, const Name &key, bool on) : Option(kind, vt, key, on) {}
    ~InlineOption() { table = &D_006A3608; func_0044E654(this); }
};

struct Header : InlineOption {
    Header(Name key) : InlineOption(&D_006BA2A0, &D_006A3A28, key, false) {}
};
struct SecondOption : InlineOption {
    u8 pad40[0x20];
    SecondOption(Name key, int v) : InlineOption(&D_006BA018, &D_006A3938, key, false) { value = v; }
};
struct FirstOption : InlineOption {
    FirstOption(Name key, int v) : InlineOption(&D_006BA2A8, &D_006A39F8, key, false) { value = v; }
};
struct Footer : InlineOption {
    int extra;
    Footer(Name key, int v) : InlineOption(&D_006BA2B8, &D_006A38D8, key, false) { value = v; extra = 0; }
};

struct Label : InlineOption {
    Label(Name key, int kind) : InlineOption((int *)kind, &D_006A3908, key, true) {}
};

extern "C" void func_00450960(Owner *self)
{
    if (func_00450C48(self)) {
        void *source = *(void **)((u8 *)entities_find_0020B130(&self->name) + 0xE0);
        Menu menu;
        Menu *m = &menu;
        func_0015DB9C(m);
        func_0015DC68(m, Header(self->name));
        for (int i = 0; i < 2; i++) {
            func_0015DC68(m, FirstOption(self->name, i));
            func_0015DC68(m, SecondOption(self->name, i));
        }
        int count = *(int *)((u8 *)source + 0x1D8);
        for (int j = 0; j < count; j++)
            func_0015DC68(m, Label(self->name, func_0010F778(source, j)));
        /* matching device: keep the final address in s0. */
        register Menu *last asm("s0") = &menu;
        func_0015DC68(last, Footer(self->name, count));
        func_0015C098(func_0015C1E8(), 10, 20, 160, 380, last);
        func_0015C0B4(func_0015C1E8(), D_006BA198);
        func_0015DC24(last);
    }
}
