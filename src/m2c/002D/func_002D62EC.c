#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct Node {
    u8 pad0[0x8];
    struct Node *next;
    u8 pad0C[0x4];
    s32 flags;
} Node;

typedef struct {
    u8 pad0[0x8];
    Node *next;
    u8 pad0C[0x4];
    s32 flags;
    u8 pad14[0xC];
    u8 o20[0x20];
    u8 o40[0x20];
    u8 o60[0x20];
    u8 pad80[0xEC - 0x80];
    s32 owner;
    u8 padF0[0x10C - 0xF0];
    s32 a10C, a110, a114;
    u8 pad118[2];
    s16 step;
    u8 pad11C[0x124 - 0x11C];
    s32 mode;
    s32 handle;
    s32 view;
} Self;

void func_002D5E5C(Self *);
void func_002D5168(Self *, s32, void *);
void func_002D527C(Self *, s32, void *);
void func_002D51BC(Self *, s32, void *);
void func_002D5314(Self *, s32, void *);
void func_002D51B0(Self *, s32, void *, s32);
s32 func_0026CC60(void);
void func_0035E474(s32);
void func_0026CD6C(f32);
void func_0026CCF0(f32);
u8 *func_002D9818(s32);
s32 func_0038AA78(void *, s32);
void Octaword_fromText(Key *, const char *);
void func_00362178(Key *);
extern char D_00699D38[];
extern char D_006FD330[];

void func_002D62EC(Self *self)
{
    char *pad;
    Key key;
    func_002D5E5C(self);
    func_002D5168(self, self->a10C, self->o20);
    if (self->mode & 0x4000) {
        func_002D527C(self, self->a110, self->o40);
    } else {
        func_002D51BC(self, self->a110, self->o40);
        if (self->mode & 0x8000)
            func_002D5314(self, self->a114, self->o60);
    }
    pad = D_00699D38;
    switch (self->step) {
    case 0:
        if (func_0038AA78(pad, 0) == 9) {
            if (self->mode & 0x8000) {
                func_0026CCF0(3.0f);
                Octaword_fromText(&key, D_006FD330);
                func_00362178(&key);
                self->step++;
                self->mode |= 0x4000;
            } else {
                func_002D51B0(self, self->a110, self->o40, 0xB4);
                self->mode |= 0x8000;
            }
        }
        if (func_0038AA78(pad, 0) == 6)
            self->mode ^= 1;
        if (func_0038AA78(pad, 0) == 7) {
            if (++self->view == 4)
                self->view = 0;
        }
        break;
    case 1: {
        Node *p;
        if (func_0026CC60())
            return;
        if (self->handle != -1)
            func_0035E474(self->handle);
        func_0026CD6C(0.3f);
        func_002D9818(self->owner);
        self->flags |= 6;
        for (p = self->next; p != 0; p = p->next)
            p->flags |= 6;
        break;
    }
    }
}
