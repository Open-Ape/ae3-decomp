#include "common.h"
#include "m2c_macros.h"
#include "game/cinema/ConteScreen.h"

M2C_UNK (***fileReader())(M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK (***LayoutSet_findText(void *, M2C_UNK (**)(M2C_UNK **)))(M2C_UNK);
M2C_UNK NamedLayout_free();
M2C_UNK TextMessage_destruct();
M2C_UNK (***SHandle_h2p(s32))(M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK Layout_clear();
M2C_UNK operator_delete();
void ConteScreen_close();
extern M2C_UNK ModalScreen_vtable;
extern M2C_UNK ConteScreen_vtable;
extern M2C_UNK (**D_006EFDD8)(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern M2C_UNK (*D_006F0A70)(M2C_UNK **);
extern M2C_UNK (*D_006F0A88)(M2C_UNK **);
extern M2C_UNK (*D_006F0DB8)(M2C_UNK **);
extern M2C_UNK (*D_006F0DC8)(M2C_UNK **);
extern M2C_UNK (*D_006F11C0)(M2C_UNK **);
extern M2C_UNK (*D_006F1250)(M2C_UNK **);
extern M2C_UNK (*D_006F1268)(M2C_UNK **);
extern M2C_UNK (*D_006F1280)(M2C_UNK **);
extern M2C_UNK (*D_006F12A0)(M2C_UNK **);
extern M2C_UNK (*D_006F12B8)(M2C_UNK **);
extern M2C_UNK (*D_006F12C8)(M2C_UNK **);
extern M2C_UNK (*D_006F12E0)(M2C_UNK **);
extern M2C_UNK (*D_006F12F8)(M2C_UNK **);
extern M2C_UNK (*D_006F1310)(M2C_UNK **);
extern M2C_UNK (*D_006F1320)(M2C_UNK **);
extern M2C_UNK (*D_006F13A0)(M2C_UNK **);
extern M2C_UNK (*D_006F13B0)(M2C_UNK **);
extern M2C_UNK (*D_006F1580)(M2C_UNK **);
extern M2C_UNK (*D_006F1600)(M2C_UNK **);
extern M2C_UNK (*D_006F1618)(M2C_UNK **);
extern M2C_UNK (*D_006F1630)(M2C_UNK **);
extern M2C_UNK (*D_006F1648)(M2C_UNK **);
extern M2C_UNK (*D_006F1660)(M2C_UNK **);
extern M2C_UNK (*D_006F1678)(M2C_UNK **);
extern M2C_UNK (*D_006F1690)(M2C_UNK **);
extern M2C_UNK (*D_006F16A8)(M2C_UNK **);
extern M2C_UNK (*D_006F16C0)(M2C_UNK **);
extern M2C_UNK (*D_006F16D8)(M2C_UNK **);
extern M2C_UNK (*D_006F16F0)(M2C_UNK **);
extern M2C_UNK (*D_006F17A0)(M2C_UNK **);

/* Destructor of the screen of a film shoot that also frees its memory. */
void ConteScreen_delete(ConteScreen *self) {
    u8 *s1 = (u8 *)self + 0x148;
    u8 *s2 = (u8 *)self + 0xE8;
    u8 *s3 = (u8 *)self + 0x88;
    u8 *s4;
    self->vtable = &ConteScreen_vtable;
    s4 = (u8 *)self + 0x28;
    if (self->unknown_8 >= 0) {
        ConteScreen_close(self);
    }
    TextMessage_destruct(&self->message);
    NamedLayout_free(s1);
    Layout_clear(s1);
    NamedLayout_free(s2);
    Layout_clear(s2);
    NamedLayout_free(s3);
    Layout_clear(s3);
    NamedLayout_free(s4);
    Layout_clear(s4);
    self->vtable = &ModalScreen_vtable;
    operator_delete(self);
}
