#include "text_message.h"

void func_001F0268(s32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);

/* Deletes the text that is shown. */
void func_002B5AB0(TextMessage *self) {
    if (!(func_0037052C(self->handle) & 0xFF)) {
        return;
    }
    func_001F0268(func_003704E8(self->handle));
}
