#include "demo_player.h"

void func_00267004(void);
void func_00279B84(DemoPlayer *); /* the destructor */
void func_0041A3B0(void *);

/* Deletes the scene. */
void func_0027A520(void)
{
    DemoPlayer *player = D_00649DB0;
    if (player != NULL) {
        func_00279B84(player);
        func_0041A3B0(player);
    }
    D_00649DB0 = NULL;
    func_00267004();
}
