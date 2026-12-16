/* matching device: -fforce-addr to preserve the menu address */
#include "common.h"

extern int D_006A3638, D_006A3878, D_006A5B48, D_006AF980, D_006A3848, D_006A5B18;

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
void func_0015C098(void *, int, int, int, int, Menu *) throw();
void func_0015C07C(void *, const struct Callback &) throw();
void func_0015C0B4(void *, char *) throw();
}

struct Choice : Label {
    Choice(void *kind) : Label(kind) { table = &D_006AF980; }
};

extern int D_006A5C10, D_006AF9B0;
struct Callback {
    int *table;
    u8 pad[4];
    Callback() : table(&D_006AF9B0) {}
    ~Callback() { table = &D_006A5C10; }
};
/* matching device: keep the base before the scaled index */
static inline void *entryAt(void **begin, u32 index)
{
    void **p;
    asm("addu %0,%1,%2" : "=r"(p) : "r"(begin), "r"(index * sizeof(void *)));
    return *p;
}
struct List { void **begin, **end, **limit; };
extern List *D_00691FCC;
extern bool D_0072D4B0;
extern "C" void func_00522C50(List *, void *) throw();
extern "C" void func_00522C48(void *) throw();
extern "C" void *_Znwj(u32) throw();
struct Alloc {
    Alloc() {}
    Alloc(const Alloc &) {}
    ~Alloc() { func_00522C48(this); }
};
static inline void init(List *list, const Alloc &allocator = Alloc())
{
    func_00522C50(list, (void *)&allocator);
}

extern "C" void func_0028FCF0()
{
    Menu menu;
    for (u32 i = 0; ; ++i) {
        if (!D_00691FCC) {
            List *list = (List *)_Znwj(sizeof(List));
            init(list);
            D_00691FCC = list;
        }
        List *list = D_00691FCC;
        void *entry = i < (u32)(list->end - list->begin) ? entryAt(list->begin, i) : 0;
        if (!entry)
            break;
        func_0015DC68(&menu, Choice(entry));
    }
    D_0072D4B0 = false;
    func_0015C098(func_0015C1E8(), 181, 20, 150, 412, &menu);
    func_0015C07C(func_0015C1E8(), Callback());
}
