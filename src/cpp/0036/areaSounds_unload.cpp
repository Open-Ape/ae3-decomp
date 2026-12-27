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
Iter tree_find_SoundResourceSlot(Map *, const void *);
int &map_get_SoundResourceSlot(Map *, const String &);
void SoundEffectManager_removeResource(void *, const char *);
void string_M_mutate(String *, u32, u32, u32);
}

/* Drops the sound effects of the current area; called when the player goes to another stage. */
extern "C" void areaSounds_unload()
{
    Iter it = tree_find_SoundResourceSlot(&D_00744D28, &D_00744D58);
    Iter end(D_00744D28.header);
    if (it.node != end.node) {
        /* matching device: preserve the register used for p. */
        register Item *p asm("t5") = (Item *)map_get_SoundResourceSlot(&D_00744D28, D_00744D58);
        /* matching device: constrain the lifetime of p. */
        __asm__("" : "+r"(p));
        p->active = 0;
        p->name.p[((s32 *)p->name.p)[-3]] = D_0072BFB4;
        /* matching device: separate adjacent operations. */
        __asm__ volatile("" : : : "memory");
        SoundEffectManager_removeResource(D_00697D4C, p->name.p);
        string_M_mutate(&D_00744D58, 0, ((s32 *)D_00744D58.p)[-3], 0);
    }
}
