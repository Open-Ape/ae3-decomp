#include "common.h"

struct NavGraph {
    void load(const void *data);
};

struct Entry {
    s32 id;
    s32 pad4;
    const void *data;
};

struct Archive {
    u8 pad[0x10];
};

struct List;
extern "C" s32 func_0026D120(List *);

struct List {
    s32 head;
    s32 cur;
    bool done() { return cur >= func_0026D120(this); }
};

struct GraphSlot {
    NavGraph *graph;
};

extern "C" {
extern char D_006E7430[];
extern GraphSlot D_00647B80[];
void func_0026DD4C(Archive *, void *);
void func_0026DDC8(Archive *);
void func_0026D030(List *);
void func_0026D0D0(List *);
void func_0026DF38(Archive *, const char *, List *);
Entry *func_0026D214(List *, s32);
s32 func_004F0FBC(s32);

/* Loads every navigation graph listed in the archive section named by D_006E7430. */
void func_004F0A5C(void *self) {
    Archive ar;
    List list;

    const char *name = D_006E7430;
    func_0026DD4C(&ar, self);
    func_0026D030(&list);
    list.cur = 0;
    func_0026DF38(&ar, name, &list);
    for (; !list.done(); list.cur++) {
        NavGraph *g = D_00647B80[func_004F0FBC(func_0026D214(&list, list.cur)->id)].graph;
        g->load(func_0026D214(&list, list.cur)->data);
    }
    func_0026D0D0(&list);
    func_0026DDC8(&ar);
}
}
