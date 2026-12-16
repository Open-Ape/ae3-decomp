#include "common.h"

struct String { char *p; };
struct Iter {
    void *node;
    Iter(void *p) : node(p) {}
    Iter(const Iter &i) : node(i.node) {}
};
struct Map { void *header; s32 count; };
struct Item {
    String name;
    u8 pad[12];
    u8 active;
};
extern "C" {
extern Map D_00744D28;
extern String D_00744D58;
extern void *D_00697D4C;
extern char D_0072BFB4;
Iter func_005B6C00(Map *, const void *);
int &func_005B71DC(Map *, const String &);
void func_0035B9D4(void *, const char *);
void func_00626D78(String *, u32, u32, u32);
}

extern "C" void func_003645D8()
{
    Iter it = func_005B6C00(&D_00744D28, &D_00744D58);
    Iter end(D_00744D28.header);
    if (it.node != end.node) {
        /* matching device: preserve the register used for p. */
        register Item *p asm("t5") = (Item *)func_005B71DC(&D_00744D28, D_00744D58);
        /* matching device: constrain the lifetime of p. */
        __asm__("" : "+r"(p));
        p->active = 0;
        p->name.p[((s32 *)p->name.p)[-3]] = D_0072BFB4;
        /* matching device: separate adjacent operations. */
        __asm__ volatile("" : : : "memory");
        func_0035B9D4(D_00697D4C, p->name.p);
        func_00626D78(&D_00744D58, 0, ((s32 *)D_00744D58.p)[-3], 0);
    }
}
