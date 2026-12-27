#include "common.h"
#include "m2c_macros.h"
#include "game/cinema/ConteScreen.h"

M2C_UNK NamedLayout_draw(void *);

/* Draws the camera window, its frame and the help of a film shoot while the screen is open. */
void ConteScreen_draw(ConteScreen *self) {
    if (self->active != 0) {
        NamedLayout_draw((u8 *)self + 0x28);
        NamedLayout_draw((u8 *)self + 0x88);
        NamedLayout_draw((u8 *)self + 0xE8);
        NamedLayout_draw((u8 *)self + 0x148);
    }
}
