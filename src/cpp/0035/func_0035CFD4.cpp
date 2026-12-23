/* func_0035CFD4: sets up a BGM track object: stores its name, then asks the sound manager singleton
 * (D_006B3EB0, created on demand) to open the stream in one of three modes. Each branch keeps its own local
 * track pointer (one shared local merges the registers differently from retail). */
#include "common.h"

struct Name { u128 a, b; };

struct Track {
    void *h;      /* 0x00 */
    s32 pad04[2];
    s32 c;        /* 0x0C */
    s32 pad10[4];
    void *src;    /* 0x20 */
};

struct Obj {
    void *vt;
    s32 pad[4];
    Track *p;     /* 0x14 */
    u8 flag;      /* 0x18 */
    u8 pad2[7];
    Name name;    /* 0x20 */
};

class Sound {
public:
    s32 func_003602BC(void *a, void *b, void *c, const char *name, s32 mode, s32 x, s32 y);
};

extern "C" {
extern char D_00713D80[];
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
void *func_0041B800(s32);
s32 func_00361AD4(void *);
s32 func_0035FE34(void *);
Name Octaword_fromText(const char *s);
void func_0035CCD0(Obj *self, Name n);
s32 strcmp(const char *, const char *);
s32 func_003628E4(void);
void *func_003629A4(void);
void *func_00362998(void);
s32 func_00362944(void *, void *);
s32 func_0036EDE8(void *);
void *func_003704E8(void *);
void *func_0036BBE0(void *);
s32 func_00400E80(void *, void *, s32);
s32 func_0035CFCC(Obj *);
s32 func_003602BC(Sound *, void *a, void *b, void *c, const char *name, s32 mode, s32 x, s32 y);
}

static inline Sound *getSound()
{
    if (D_006B3EB0 == 0) {
        void *p = func_0041B800(0x34);
        func_00361AD4(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        func_0035FE34(D_006B3EB0);
    }
    return (Sound *)D_006B3EB0;
}

extern "C" void func_0035CFD4(Obj *self, void *a1, void *a2, void *a3, void *t0, const char *name, u8 t2)
{
    s32 flag;

    func_0035CCD0(self, Octaword_fromText(name));
    flag = 0;
    if (strcmp(name, D_00713D80) == 0) {
        Track *t = self->p;
        *(s32 *)t = func_003602BC(getSound(), a2, a3, t0, name, 2, 0, 0);
    } else if (func_003628E4() != 0) {
        flag = 1;
        if (a1 == 0) {
            Track *t = self->p;
            *(s32 *)t = func_003602BC(getSound(), func_003629A4(), 0, 0, name, 3, 1, 0);
        } else {
            func_00362944(a2, a1);
            func_0036EDE8(a2);
            func_0036EDE8(a1);
            Track *t = self->p;
            *(s32 *)t = func_003602BC(getSound(), func_003629A4(), 0, t0, name, 3, 1, 0);
        }
    } else {
        Track *t = self->p;
        *(s32 *)t = func_003602BC(getSound(), a2, a3, t0, name, 1, 0, t2);
    }
    if (flag == 0) {
        Track *t = self->p;
        t->src = a1;
        t->c = func_00400E80(func_0036BBE0(func_003704E8(t->h)), self->p->src, 2);
    } else {
        Track *t = self->p;
        self->flag = 1;
        t->src = func_00362998();
        Track *u = self->p;
        u->c = func_00400E80(func_0036BBE0(func_003704E8(u->h)), self->p->src, 2);
    }
    func_0035CFCC(self);
}
