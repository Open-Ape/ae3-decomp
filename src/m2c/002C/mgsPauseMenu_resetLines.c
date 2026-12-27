#include "common.h"

typedef struct {
    s32 a;
    s32 pad4[3];
    s32 b;
    s32 pad14[3];
} E_func_002CAB44;

typedef struct {
    s32 c;
    s32 pad4[3];
} F_func_002CAB44;

typedef struct {
    u8 pad[0x20];
    E_func_002CAB44 e[4];
    F_func_002CAB44 f[4];
} Sub_func_002CAB44;

typedef struct {
    s32 unk0;
    s32 unk4;
    Sub_func_002CAB44 sub;
} S_func_002CAB44;

static inline Sub_func_002CAB44 *Fields(S_func_002CAB44 *p) { return &p->sub; }

/* Sets the animation of the four menu lines back to its beginning, ready for the next opening. */
void mgsPauseMenu_resetLines(void *unused, S_func_002CAB44 *p)
{
    s32 i = 0;
    Sub_func_002CAB44 *s;

loop:
    Fields(p)->e[i].a = 0;
    Fields(p)->e[i].b = 0;
    Fields(p)->f[i].c = 0;
    /* matching device: reserve a scratch register during the loop update. */
    __asm__("" : "=&r"(s), "+r"(i) : "r"(p));
    i++;
    if (i < 4) {
        goto loop;
    }
}
