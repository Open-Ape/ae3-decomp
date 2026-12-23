#include "demo_player.h"

void func_00279B84(DemoPlayer *); /* the destructor */
void func_0041A3B0(void *);
void *func_0041B800(u32);
void func_0051A288(DemoPlayer *); /* the constructor */
void func_00279D14(DemoPlayer *, const char *name, u8 kind);

/* Loads a scene; the last one is deleted. */
void func_0027A14C(const char *name, u8 kind)
{
    DemoPlayer *player = D_00649DB0;
    if (player != NULL) {
        func_00279B84(player);
        func_0041A3B0(player);
    }
    player = func_0041B800(sizeof(DemoPlayer));
    func_0051A288(player);
    D_00649DB0 = player;
    func_00279D14(player, name, kind);
}
