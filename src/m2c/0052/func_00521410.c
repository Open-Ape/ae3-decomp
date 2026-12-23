#include "common.h"

typedef struct Ent { s32 a, b, c, d; } Ent;

typedef struct Mgr {
    Ent *ents;      /* 0x00 */
    s32 cap;        /* 0x04 */
    u16 *free;      /* 0x08 */
    s32 nfree;      /* 0x0C */
    u8 list[0x10];  /* 0x10 */
    u8 w20[4];      /* 0x20 */
    s32 w24;        /* 0x24 */
} Mgr;

extern char D_006EE7D8[];
extern char D_006EE7E0[];

void func_0052211C(Mgr *, s32);
void func_0036F150(void *, s32, s32, s32);
void func_0036D498(void *);
s32 func_00521D50(Mgr *, const char *, s32, s32);
void func_003AE730(s32, s64);
s32 func_002538CC(void);
s32 _ZN5TexDb9createTM2Eiiib(s32, s32, s32, s32);
void func_0028AC98(s32);

static inline s32 Mgr_Add(Mgr *self, const Ent *pe)
{
    s32 i;
    if (self->nfree < self->cap) {
        i = self->free[self->nfree++];
    } else {
        i = -1;
    }
    *(Ent *)((u8 *)self->ents + (i << 4)) = *pe;
    return i;
}

void func_00521410(Mgr *self, s32 arg, s32 count)
{
    s32 tm;
    s32 r;

    func_0052211C(self, count);
    func_0036F150(self->list, 0x190, 0x20, 0);
    func_0036D498(self->w20);
    self->w24 = 0;
    if (arg) {
        Ent tmp;
        func_00521D50(self, D_006EE7D8, arg, 0);
        tmp = self->ents[0];
        func_003AE730(tmp.b, 1);
        tmp.d = 1;
        Mgr_Add(self, &tmp);
        tmp.d = 2;
        Mgr_Add(self, &tmp);
        tmp.d = 3;
        Mgr_Add(self, &tmp);
    }
    tm = _ZN5TexDb9createTM2Eiiib(0, 0x200, func_002538CC() / 8 * 32, 1);
    r = func_00521D50(self, D_006EE7E0, tm, 0);
    *(s32 *)(((Ent *)((u8 *)self->ents + (r << 4)))->b + 4) = 7;
    func_0028AC98(tm);
}
