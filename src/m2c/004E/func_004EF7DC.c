/* Field names are inferred from access offsets and use. */
#include "common.h"

typedef struct {
    void *vt;
    u8 active;
    u8 gap5;
    _Bool flag6, flag7;
    s32 state;
    u8 gapC[0x38];
    s32 timer;
} State;

void func_001656F4(s32);
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_killKinds(s32);
void entities_setRunningKinds(s32);
void func_0020C5CC(s32);
void func_00255B34(void);
void func_0026CF50(f32);
void ***func_00281870(void);
s32 func_00281994(void ****);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
s32 **func_004F05E8(s32);
extern void *D_006A3318;
extern void *D_006A331C;

void func_004EF7DC(State *self)
{
    s32 first, second;
    self->flag7 = 0;
    /* matching device: keep the first flag constant local to this store. */
    u8 on = 1;
    /* matching device: limit scheduling across this statement. */
    __asm__ volatile("" ::: "memory");
    /* matching device: limit reordering at this point. */
    __asm__("" : "+r"(on));
    self->active = on;
    self->timer = 0;
    func_00255B34();
    func_0020AD90(&first, 7, 0, 0, 0);
    entities_killKinds(first);
    func_0020AD90(&second, 1, 5, 0, 0);
    entities_setRunningKinds(second);
    *(s64 *)(func_00281994((void ****)func_00281870()) + 0x58) = 2;
    func_0020C5CC(1);
    func_002ABCA0(D_006A3318, 0.0f, 0.08f);
    func_002B8354(D_006A331C, 0.0f, 0.08f);
    func_0026CF50(10000.0f);
    self->state = 0;
    self->flag6 = 0;
    func_001656F4(0);
    *((u8 *)func_004F05E8(0) + 0x1C) = 1;
}
