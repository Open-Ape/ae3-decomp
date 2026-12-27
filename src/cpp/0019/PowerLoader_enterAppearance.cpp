#include "common.h"
#include "game/enemies/PowerLoader.h"

extern const void *PowerLoader_AppearanceJumpContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&PowerLoader_AppearanceJumpContinuation_vtable) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);
typedef int v4si __attribute__((vector_size(16)));

/* lane y of a quad as a float (prot3w + the game's lane read) */
static inline f32 GetY(u128 v)
{
    f32 f;
    v4si t = __builtin_mips5900_prot3w((v4si)v);
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Body {
    u8 pad[0x40];
    u128 pos;
};
extern "C" u128 powerLoader_findGroundWithin(u128 *, s32, f32);
extern "C" void enemy_Jump_begin(void *, s32, f32, f32, f32, f32);
extern "C" void Puppet_play(Body *, void *, s32, s32);

/* Begins the appearance jump toward the height found within 200 units above or below the loader, using its current
 * height if the probe misses. */
extern "C" int PowerLoader_enterAppearance(PowerLoader *p)
{
    static Handler handler;
    u128 tmp = ((Body *)p->body)->pos;
    f32 y = GetY(powerLoader_findGroundWithin(&tmp, 0, 200.0f));
    register f32 py asm("$15"); /* matching device: register pin */
    __asm__("sll %0,%1,0" : "=r"(py) : "r"(__builtin_mips5900_prot3w((v4si)((Body *)p->body)->pos)));
    enemy_Jump_begin(&p->child3, 0, py, y, 10.0f, 196.0f);
    p->port574_value = &handler;
    enemy_ActionMachine_dispatch(&p->part580, 3);
    Puppet_play((Body *)p->body, ((Table *)p->table)->get(2), 0, 0);
    return 0;
}
