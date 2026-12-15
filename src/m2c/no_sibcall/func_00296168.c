#include "common.h"

typedef struct Obj Obj;
struct Obj {
    struct {
        u8 pad0[0x1C];
        s32 (*f1C)(Obj *, s32);
    } *vt;
};

typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 pad5[3];
    Obj *p8;
    u8 padC[8];
    s32 f14;
    u8 pad18[0x12C];
    s32 f144;
    s32 state;
    f32 f14C;
    s32 f150;
    s32 f154;
    s32 f158;
    u8 pad15C[4];
    u8 f160[4];
} Self;

void func_00202DE8(f32, f32);
s32 func_0036A4B8(s32, s32);
s32 func_0038AA78(void *, s32);
void func_00362D14(s32, s32);
void func_00362C1C(s32);
void func_00363028(s32);
s32 func_0036A2D8(s32, const char *);
void func_0035E474(s32);
f32 func_003679A4(s32, f32);
void func_0035E678(s32, s32);
s32 func_00362A4C(s32, s32);
void func_00362C94(s32);
s32 func_0035E404(void *);
void func_0035E5FC(s32, s32);
void func_0035E4AC(s32);
extern char D_00699D38[];
extern s32 D_006981D8, D_006981A8;
extern f32 D_00635488;
extern char D_006F0C28[];

void func_00296168(Self *self)
{
    switch (self->state) {
    case 0: {
        f32 half = 0.5f;
        func_00202DE8(0.0f, half);
        self->f14C = half;
        self->state = 1;
        break;
    }
    case 1:
        if (self->f14C > 0.0f) {
            self->f14C -= D_00635488;
        } else if (self->f144 == 1) {
            self->f150 = func_00362A4C(self->p8->vt->f1C(self->p8, self->f14), 1);
            func_00362C94(self->f150);
            self->state = 2;
        } else {
            self->f154 = func_0035E404(self->f160);
            func_0035E5FC(self->f154, 1);
            func_0035E4AC(self->f154);
            self->state = 2;
        }
        break;
    case 2:
        if (func_0038AA78(D_00699D38, 0) == 6) {
            if (self->f144 == 1) {
                func_00362D14(self->f150, 0);
                func_00362C1C(self->f150);
                func_00363028(self->f150);
                self->f158 = func_0036A2D8(D_006981D8, D_006F0C28);
            } else {
                func_0035E474(self->f154);
                self->f154 = -1;
            }
            self->state = 3;
        } else if (self->f144 != 1) {
            func_0035E678(self->f154, func_003679A4(D_006981A8, 1.0f) * 100.0f);
        }
        break;
    case 3:
        if (self->f144 != 1 || func_0036A4B8(D_006981D8, self->f158)) {
            func_00202DE8(1.0f, 0.5f);
            self->b4 = 1;
            self->state = 4;
        }
        break;
    }
}
