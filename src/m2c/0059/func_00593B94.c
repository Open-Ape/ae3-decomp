#include "common.h"
#include "m2c_ee_packed.h"

typedef struct Info { u8 pad0[0x40]; s32 level; } Info;
typedef struct Mid { u8 pad0[0x148]; Info *info; } Mid;
typedef struct Res { u8 pad0[8]; Mid *mid; } Res;
typedef struct Body {
    u8 pad0[0xD0];
    s128 vel;
    u8 padE0[0x3D0 - 0xE0];
    u8 anim[4];
} Body;
typedef struct Obj {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x1C];
    u8 sub[0x58];
    u8 flag;
    u8 pad99[3];
    f32 timer;
    u8 padA0[0x184 - 0xA0];
    s32 level;
} Obj;

Res *func_00344D90(Body *);
void func_00353C74(void *);
void func_00349B50(void *, void *);
extern s32 D_0070D0E0;

s32 func_00593B94(Obj *p)
{
    Body *body = p->body;
    s32 level = func_00344D90(body)->mid->info->level;
    if (level < p->level) {
        p->level = level;
        func_00353C74(p->sub);
        p->flag = 0;
        p->timer = 7.0f;
        func_00349B50(body->anim, &D_0070D0E0);
    }
    /* matching device: include/m2c_ee_packed.h ppacw asm helper builds the zero vector */
    body->vel = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
    return 0;
}
