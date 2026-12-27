#include "common.h"
#include "m2c_macros.h"
#include "game/tables/WarpGateScreen.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK screen_ignoreDelay();
M2C_UNK WarpGateScreen_open();

/* Every frame: opens the stage choice once the screen is active, and keeps a long frame from starting the half frame
 * rate; the steps of the menu draw the pictures. */
void WarpGateScreen_draw(WarpGateScreen *self) {
    if (self->enabled != 0 && self->active == 0) {
        WarpGateScreen_open(self);
    }
    screen_ignoreDelay();
}
