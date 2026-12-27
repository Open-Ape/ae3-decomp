#include "common.h"
#include "screen_layout.h"

typedef struct Obj {
    u8 pad00[0x10];
    char name[0x20];
    s32 handle;
    s32 state;
} Obj;

extern char D_006E6DF8[];
extern char D_006E6E50[];
extern u8 menuKeys[];
s32 sprintf(char *, const char *, ...);
s32 text_createUtf8(char *, char *);
s32 SHandle_h2p(s32);
s32 MenuKeys_get(void *, s32);
void entities_setRunningKinds(s32);
void entities_clearRunsAlways(void);
void CTask_kill(s32);

/* Shows the text that a demo with this name belongs here and returns 0 once the player has confirmed it. */
s32 StrDemoPlaceholder_isRunning(Obj *self) {
    char buf[0x80];

    if (self->state == 0) {
        sprintf(buf, D_006E6DF8, self->name);
        self->handle = text_createUtf8(D_006E6E50, buf);
        PLACE_LABEL(SHandle_h2p(self->handle), m2c_ee_vec4_bits(64.0f, 200.0f, 1.0f, 1.0f));
        self->state++;
    } else if (MenuKeys_get(menuKeys, 0) == 5) {
        entities_setRunningKinds(-1);
        entities_clearRunsAlways();
        CTask_kill(SHandle_h2p(self->handle));
        return 0;
    }
    return 1;
}
