#include "common.h"

typedef struct {
    u8 pad[0x100];
    f32 f100;
} Sub;

typedef struct {
    u8 pad0[0x238];
    s32 h238;
    u8 pad23C[0x14];
    Sub *p250;
    f32 f254;
    u8 pad258[0x50];
    s32 state2A8;
    s32 pad2AC;
    s32 flag2B0;
    u8 pad2B4[0x2D30 - 0x2B4];
    u8 b2D30;
} Obj;

typedef struct { u128 a, b; } Name;

extern char D_006942F0[];
extern char D_00701C40[];
s32 func_0025B1E0(void *);
void func_0025B2AC(void *);
void func_0025B284(void *, s32);
void func_002EBF94(Obj *, char *);
void func_002EC93C(Obj *, s32);
void func_002ED3DC(Obj *, s32, void *);
void func_002EC0C0(Obj *);
void func_002EB964(Obj *);
void Octaword_fromText(Name *, const char *);
void func_0028FA34(s32, Name *, f32, f32);

void func_002ED744(Obj *self, void *arg1)
{
    s32 st;

    switch (func_0025B1E0(arg1)) {
    case 0:
        self->flag2B0 = 0;
        self->state2A8 = 4;
        func_002EBF94(self, D_006942F0);
        self->p250->f100 = self->f254;
        func_002EC93C(self, 1);
        func_0025B2AC(arg1);
        break;
    case 2:
        if (self->p250->f100 == self->f254) {
            self->flag2B0 = 0;
            func_0025B284(arg1, 1);
        }
        break;
    case 1:
        if (self->flag2B0 != 0) {
            if (self->b2D30 != 0) {
                Name n;
                Octaword_fromText(&n, D_00701C40);
                func_0028FA34(self->h238, &n, 1.0f, 1.0f);
            }
            self->state2A8 = 4;
            self->p250->f100 = 0.0f;
            func_0025B2AC(arg1);
        }
        break;
    }
    st = self->state2A8;
    if (st == 4) {
        self->state2A8 = 0;
    } else if (self->flag2B0 == 0 || !(self->p250->f100 < self->f254 * 0.5f)) {
        self->flag2B0 = 0;
        if (st != 0) {
            func_002ED3DC(self, -1, arg1);
            func_002EC93C(self, 0);
        }
    }
    func_002EC0C0(self);
    func_002EB964(self);
}
