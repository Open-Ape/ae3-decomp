#include "common.h"

typedef struct {
    s32 v;
    u8 pad[12];
} Cell;

typedef struct {
    Cell a[12];
    s32 flag;
    u8 padC4[12];
    Cell b[5][2];
    Cell c[5];
    Cell d[5][2];
    Cell e[5][6];
} Sub;

typedef struct {
    u8 pad[8];
    Sub sub;
} Obj;

/* Puts all pictures of the list of save files to the same frame of their animation; used with 0 before the list opens. */
void mgsSaveScreen_setListFrame(void *unused, Obj *o, s32 v)
{
    s32 i, j, k;
    Sub *s;

    i = 0;
loop:
    {
        u8 *e = (u8 *)o + i * 16;
        *(s32 *)(e + 8) = v;
    }
    i++;
    if (i < 12)
        goto loop;
    for (j = 0; j < 5; j++) {
        for (k = 0; k < 6; k++) {
            s = &o->sub;
            s->e[j][k].v = v;
            if (k < 2) {
                s->d[j][k].v = v;
                s->b[j][k].v = v;
            }
        }
        s->c[j].v = v;
    }
    o->sub.flag = v;
}
