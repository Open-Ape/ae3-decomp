#include "common.h"
#include "m2c_macros.h"
#include "game/cinema/ConteScreen.h"

M2C_UNK TextMessage_construct(void *);
M2C_UNK Matrix_construct(void *);
M2C_UNK NamedLayout_construct(void *);
extern M2C_UNK ConteScreen_vtable;

/* Prepares the screen of a film shoot, still closed and without pictures. */
void ConteScreen_construct(ConteScreen *self) {
    self->vtable = &ConteScreen_vtable;
    self->unknown_4 = 0;
    self->unknown_8 = -1;
    self->active = 0;
    NamedLayout_construct((u8 *)self + 0x28);
    NamedLayout_construct((u8 *)self + 0x88);
    NamedLayout_construct((u8 *)self + 0xE8);
    NamedLayout_construct((u8 *)self + 0x148);
    TextMessage_construct(&self->message);
    Matrix_construct((u8 *)self + 0x200);
    self->sound = 0;
}
