#include "common.h"

typedef struct Str {
    char *p;
} Str;

typedef struct Obj {
    Str s0;
    s32 pad[2];
    Str s1;
    Str s2;
    Str s3;
    Str s4;
} Obj;

extern Obj *D_0063F968;
extern u8 D_0072BFB4;
s32 fontFiles_loadMain(char *p);
s32 textSystem_loadFont(Str *s);

#define LEN(s) (((s32 *)(s)->p)[-3])

/* Loads all fonts that the language needs: the main one and those for further signs, at the start. */
void fontFiles_loadAll(void)
{
    Obj *o = D_0063F968;
    o->s0.p[LEN(&o->s0)] = D_0072BFB4;
    fontFiles_loadMain(o->s0.p);
#ifndef VERSION_SCPS_15096
    if (LEN(&D_0063F968->s1) != 0) {
        textSystem_loadFont(&D_0063F968->s1);
    }
    if (LEN(&D_0063F968->s2) != 0) {
        textSystem_loadFont(&D_0063F968->s2);
    }
    if (LEN(&D_0063F968->s3) != 0) {
        textSystem_loadFont(&D_0063F968->s3);
    }
    if (LEN(&D_0063F968->s4) != 0) {
        textSystem_loadFont(&D_0063F968->s4);
    }
#endif
}
