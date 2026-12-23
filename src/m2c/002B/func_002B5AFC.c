#include "text_message.h"

void func_001E45A0(TextLabel *, s32);
void func_001E744C(TextLabel *, s32);
void func_001E7484(TextLabel *, s32);
TextLabel *func_003704E8(s32);
/* matching device: the definition takes no second argument. */
s32 func_0037052C(s32, u8);

/* Chooses between a text that goes on, page by page, and one that stays. In the later versions a text that stays also
   comes at once. */
void func_002B5AFC(TextMessage *self, s32 goesOn) {
    u8 on = goesOn;

    if (on != 0) {
        self->stays = 0;
#ifndef VERSION_SCPS_15096
        self->instant = 0;
#endif
        self->showsNextPage = 1;
    } else {
        self->showsNextPage = 0;
        self->stays = 1;
#ifndef VERSION_SCPS_15096
        self->instant = 1;
#endif
    }
    if ((u8)func_0037052C(self->handle, on)) {
        func_001E744C(func_003704E8(self->handle), self->stays);
#ifndef VERSION_SCPS_15096
        func_001E7484(func_003704E8(self->handle), self->instant);
#endif
        func_001E45A0(func_003704E8(self->handle), self->showsNextPage);
    }
}
