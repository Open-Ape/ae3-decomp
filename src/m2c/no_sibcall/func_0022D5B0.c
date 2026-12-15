#include "common.h"

typedef struct Item Item;
typedef struct {
    void (*fn0)(Item *, s32);
} ItemVt;
struct Item {
    ItemVt *vt;
};

typedef struct Obj Obj;
typedef struct {
    u8 pad[8];
    Item *(*find)(Obj *, u128);
} ObjVt;
struct Obj {
    ObjVt *vt;
};

typedef struct {
    u8 pad[0x20];
    Obj *obj;
    u8 pad24[0xC];
} Entry;

typedef struct {
    u8 pad[4];
    Entry *entries;
} Table;

extern s32 D_006496FC;
extern Table *D_00647C94;
extern u128 D_006E6DC0;
extern void *func_0015C1E8(void);
extern s32 func_0015C180(void *);
extern void func_0015C148(void *);

void func_0022D5B0(void)
{
    if (D_006496FC & 0x200) {
        void *h = func_0015C1E8();
        s32 n = func_0015C180(h);
        s32 last = n - 1;
        if (n > 0) {
            u8 *e = (u8 *)D_00647C94->entries + last * sizeof(Entry);
            Obj *o = ((Entry *)e)->obj;
            Item *it = o->vt->find(o, D_006E6DC0);
            if (it != 0) {
                it->vt->fn0(it, 1);
                func_0015C148(h);
            }
        }
    }
}
