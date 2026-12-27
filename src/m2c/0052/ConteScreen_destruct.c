#include "common.h"
#include "m2c_macros.h"
#include "game/cinema/ConteScreen.h"

M2C_UNK NamedLayout_free();
M2C_UNK TextMessage_destruct();
M2C_UNK (***MemoryManager_allocate(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK);
M2C_UNK Layout_clear();
M2C_UNK (***DirLightVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
M2C_UNK (***PointLightVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
M2C_UNK (***HemiSphLightVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
M2C_UNK (***AmbientVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
M2C_UNK (***SpotLightVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
M2C_UNK ConteScreen_close();
extern M2C_UNK ModalScreen_vtable;
extern M2C_UNK ConteScreen_vtable;

/* Destructor of the screen of a film shoot; closes the screen first if it is still open. */
void ConteScreen_destruct(ConteScreen *self) {
    M2C_UNK **temp_s1;
    M2C_UNK **temp_s2;
    M2C_UNK **temp_s3;
    M2C_UNK **temp_s4;

    temp_s1 = (u8 *)self + 0x148;
    temp_s2 = (u8 *)self + 0xE8;
    temp_s3 = (u8 *)self + 0x88;
    self->vtable = &ConteScreen_vtable;
    temp_s4 = (u8 *)self + 0x28;
    if (self->unknown_8 >= 0) {
        ConteScreen_close(self);
    }
    TextMessage_destruct(&self->message);
    NamedLayout_free(temp_s1);
    Layout_clear(temp_s1);
    NamedLayout_free(temp_s2);
    Layout_clear(temp_s2);
    NamedLayout_free(temp_s3);
    Layout_clear(temp_s3);
    NamedLayout_free(temp_s4);
    Layout_clear(temp_s4);
    self->vtable = &ModalScreen_vtable;
}
