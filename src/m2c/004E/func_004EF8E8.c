#include "common.h"
#include "m2c_macros.h"

void entities_setRunningKinds(s32);
void entities_clearRunsAlways(void);
int func_0020BA94(void);
int getPlayer(void);
s32 func_0022C810(void);
void func_00254094(void *, f32);
void func_002540E4(void *, s128, s128, s128, f32);
void func_00254280(void *);
void func_0026CC74(u8);
void func_0026CCC0(void);
void func_0026CCF0(f32);
void func_0026CF50(f32);
void func_0027A1DC(f32);
void func_0027A500(void);
void func_0027A520(void);
s32 func_0027A568(void);
void func_0027A590(void);
s32 func_0027A62C(void);
void ***func_00281870(void);
s32 func_00281994(void ****);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
int func_0032D214(void);
void func_0037744C(void);
void *func_004F05E8(s32);
void func_004F07A8(void *);

extern f32 D_00635488;
extern void *D_0064943C;
extern void *D_006A3318;
extern void *D_006A331C;
extern s128 D_006E6E60;
extern s128 D_006E6E70;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* Method offsets and flag names are inferred from the paired virtual calls. */
typedef struct Object Object;
typedef struct {
    void (*enable)(Object *, int);
    void *slot4;
    Object *(*find)(Object *, s128);
    void (*show)(Object *, int);
} Methods;
struct Object { Methods *vt; };
typedef struct {
    void *vt;
    u8 pending, flag, ready, fast;
    s32 frame, wait;
    u8 pad[0x34];
    s32 state;
} Action;

static inline void toggle(int on)
{
    Object *obj = (Object *)getPlayer();
    if (obj) {
        Object *item = obj->vt->find(obj, D_006E6E60);
        if (item)
            item->vt->show(item, on);
    }
    obj = (Object *)func_0032D214();
    if (obj) {
        Object *item = obj->vt->find(obj, D_006E6E70);
        if (item)
            item->vt->enable(item, on);
    }
}

static inline s128 withW(s128 v, f32 w)
{
    v4si pair;
    /* matching device: combine the W lane and the existing vector before rotating. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(w), "r"(v));
    v4si upper = __builtin_mips5900_prot3w(pair);
    return (s128)__builtin_mips5900_pcpyld((v2di)upper, (v2di)v);
}

s32 func_004EF8E8(Action *p)
{
    p->frame++;
    if (!p->ready && p->frame >= 2)
        func_004F07A8(p);
    if (!p->ready)
        return 1;

    func_0037744C();
    toggle(0);
    if (p->pending) {
        switch (p->state) {
        case 0:
            if (func_0027A568() && p->frame >= 11) {
                func_0027A590();
                func_0026CC74(0);
                p->state = 1;
                p->wait = 0;
            }
            p->flag = 0;
            break;
        case 1:
            func_0027A1DC(D_00635488);
            p->wait++;
            if (func_0027A62C() || (p->wait >= 61 && func_0022C810())) {
                if (func_0027A62C()) {
                    p->fast = 0;
                } else {
                    func_0026CCF0(0.01f);
                    p->fast = 1;
                }
                p->state = 2;
            }
            break;
        case 2:
            func_0027A500();
            p->pending = 0;
            break;
        }
        return 1;
    }

    func_0027A520();
    u8 *data = (u8 *)func_0020BA94();
    s128 second = M2C_FIELD(data, s128 *, 0x40);
    func_002540E4(D_0064943C, withW(M2C_FIELD(data, s128 *, 0x30), 1.0f),
                  withW(second, 1.0f), M2C_FIELD(data, s128 *, 0x50), 0.0f);
    func_00254094(D_0064943C, M2C_FIELD(data, f32 *, 0x84));
    func_00254280(D_0064943C);
    entities_setRunningKinds(-1);
    entities_clearRunsAlways();
    func_002ABCA0(D_006A3318, 1.0f, 0.08f);
    func_002B8354(D_006A331C, 1.0f, 0.08f);
    func_0026CCC0();
    M2C_FIELD(func_00281994((void ****)func_00281870()), s64 *, 0x58) = -1;
    toggle(1);
    M2C_FIELD(func_004F05E8(0), u8 *, 0x1C) = 0;
    func_0026CF50(p->fast ? 0.2f : 0.4f);
    return 0;
}
