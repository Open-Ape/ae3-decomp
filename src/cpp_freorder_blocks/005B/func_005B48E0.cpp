/* matching device: -freorder-blocks places the return before the loop body. */
#include "common.h"

extern "C" u8 D_0072BFB4;

struct Str {
    char *p;
    const char *c_str()
    {
        p[*(s32 *)(p - 12)] = D_0072BFB4;
        return p;
    }
};

struct Item {
    u8 pad[0x14];
    Str name;
};

struct List {
    s32 pad;
    Item **start;
    Item **end;
};

struct Mgr {
    u8 pad[8];
    List *list;
};

extern "C" {
extern Mgr *D_00697D28;
extern char D_007138E8[];
extern char D_00713908[];
void func_00358388(void *, const char *, ...);
}

extern "C" void func_005B48E0(void *out)
{
  func_00358388(out, D_007138E8);
  Item **it = D_00697D28->list->start;
  for (;;) {
    if (it == D_00697D28->list->end) {
        /* matching device: keep the output pointer live on the early return. */
        __asm__ volatile("" : : "r"(out));
        return;
    }
    Item *e = *it++;
    func_00358388(out, D_00713908, e->name.c_str());
  }
}
