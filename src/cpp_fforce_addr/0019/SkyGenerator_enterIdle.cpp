/* matching device: -fforce-addr for instruction scheduling and register allocation. */
#include "common.h"
#include "game/enemies/SkyGenerator.h"

typedef int v4si __attribute__((vector_size(16)));
struct Vec {
    v4si q;
    Vec() {}
    Vec(v4si a) : q(a) {}
    Vec(const Vec &o) : q(o.q) {}
};
struct N { u128 a, b; };
struct C { u8 pad[8]; s32 h8; };
struct B { u8 pad[0x38]; C *h38; s32 h3C; };
struct Q { u8 pad[0x40]; v4si q40; };
extern "C" {
extern N D_006D2350;
void Puppet_play(void *, s32, s32, s32);
}
extern "C" s32 enemySound_playAt(void *, N *, v4si *, f32);

/* Plays the idle motion and starts the nearby flight sound at the puppet's position on entering Idle. */
extern "C" s32 SkyGenerator_enterIdle(SkyGenerator *p)
{
    s32 lim = 2;
    B *b = (B *)p->table;
    s32 a;
    if (lim < b->h3C) {
        a = b->h38->h8;
    } else {
        a = 0;
    }
    Puppet_play((Q *)p->model, a, 0, 0);
    {
        N n;
        v4si q;
        q = ((Q *)p->model)->q40;
        n = D_006D2350;
        enemySound_playAt((u8 *)&p->effect, &n, &q, 1.0f);
    }
    return 0;
}
