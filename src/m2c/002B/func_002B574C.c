#include "text_message.h"

s32 func_0042BDA0(char *, u32, const char *, const char *);
extern const char D_006F7550[];

/* Sets the style of the texts to come. */
void func_002B574C(TextMessage *self, const char *name) {
    func_0042BDA0(self->styleName, sizeof(self->styleName), D_006F7550, name);
}
