#include "common.h"
typedef struct { s128 lo, hi; } Key;
typedef struct { void *field[7]; } Values;
typedef struct { u8 pad[0x20]; Values values; } Config;
typedef struct {
    u8 pad[0x1C];
    int active, index, unused;
    _Bool locked;
    int selection;
    Values values;
} Panel;

s32 *func_002716BC(void);
void func_0028419C();
s32 func_003713F8(void *, const Key *);
void func_0038BE60(void *, void (*)());
f32 func_0038BEB0(void *, f32, f32, f32);
void func_00536990();
void func_00536F1C();
void func_00537CAC(s32, f32);
void func_00538AE0(void *, f32, f32);
void func_00539094();
void func_005391A4(s32, f32);
void func_0053A288(s32, f32);
void func_0053A330(s32, f32);
void func_0029F068();                               /* static */
extern Config D_00649910;
extern u8 D_006925C8;
extern u8 D_006925CC;
extern void *D_006925DC;
extern s32 D_006925E4;
extern s32 D_006925EC;
extern Panel *D_006925F8;
extern s32 D_006925FC;
extern s32 D_00692604;
extern Key D_006F3410;
extern f32 D_0073FE6C;
extern f32 D_0073FE74;

void func_0029F39C(void) {
    void *table;
    s32 temp_v0;
    u32 var_a1;
    Panel *panel;
    Key key;

    if (D_006925CC == 0) {
        panel = D_006925F8;
        panel->values = D_00649910.values;
        panel->index = 0;
        panel->locked = 0U;
        D_0073FE6C = 0.0f;
        panel->selection = 0U;
        D_0073FE74 = 0.0f;
        panel->active = 1;
        table = func_002716BC();
        key = D_006F3410;
        temp_v0 = func_003713F8(table, &key) - 1;
        panel->selection = temp_v0;
        var_a1 = -1U;
        panel->index = (s32) (0x3F - (temp_v0 * 9));
        if (D_006925F8->locked == 0) {
            var_a1 = D_006925F8->selection;
        }
        {
            /* matching device: keep the a1 argument live during call setup. */
            register __typeof__(var_a1) arg asm("a1") = var_a1;
            __asm__("" :  : "r"(arg));
            func_00539094(D_006925FC, arg, 0);
        }
        func_0053A330(D_00692604, 3.0f);
        D_006925CC = 1;
    }
    func_0028419C();
    if (D_0073FE6C >= 1.0f) {
        func_0038BE60(&D_006925C8, func_0029F068);
    }
    func_00536990(D_006925DC, 1);
    func_00536F1C(D_006925E4, 1);
    func_0053A288(D_00692604, D_0073FE74);
    func_005391A4(D_006925FC, D_0073FE74);
    func_00538AE0(D_006925F8, D_0073FE6C, D_0073FE6C);
    func_00537CAC(D_006925EC, D_0073FE6C);
    D_0073FE6C = func_0038BEB0(&D_006925C8, D_0073FE6C, 0.08f, 1.0f);
    D_0073FE74 = func_0038BEB0(&D_006925C8, D_0073FE74, 0.16f, 1.0f);
}
