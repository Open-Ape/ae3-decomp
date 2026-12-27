#include "common.h"

typedef struct {
    s32 a;
    s32 pad4[3];
    s32 b;
    s32 pad14[3];
} E_func_002CA93C;

typedef struct {
    s32 c;
    s32 pad4[3];
} F_func_002CA93C;

typedef struct {
    E_func_002CA93C e[2];
    F_func_002CA93C f[2];
} Sub_func_002CA93C;

typedef struct {
    s32 unk0;
    s32 unk4;
    Sub_func_002CA93C sub;
} S_func_002CA93C;

static inline Sub_func_002CA93C *Fields(S_func_002CA93C *p) { return &p->sub; }

/* Sets the animation of the yes and no pictures back to its beginning. */
void mgsPauseMenu_resetAnswers(void *unused, S_func_002CA93C *p)
{
    s32 i = 0;
    Sub_func_002CA93C *s;

loop:
    Fields(p)->e[i].a = 0;
    Fields(p)->e[i].b = 0;
    Fields(p)->f[i].c = 0;
    /* matching device: reserve a scratch register during the loop update. */
    __asm__("" : "=&r"(s), "+r"(i) : "r"(p));
    i++;
    if (i < 2) {
        goto loop;
    }
}
