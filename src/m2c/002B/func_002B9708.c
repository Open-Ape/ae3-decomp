/* Inferred from the flag at +4 and the shared base passed to the state transition. */
#include "common.h"

typedef struct { u32 state; u8 active; } Gate;
extern Gate D_006926F0;
extern void *D_006A3318, *D_006A331C, *D_0074069C;
extern char D_006F7BA8[];
extern u8 D_0073FF3A;
void *_Znwj(u32);
void _ZdlPv(void *);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
void func_003885BC(void *);
void func_00388608(void *);
s32 func_0038872C(s32, s32);
void func_00388780(void *);
s32 func_00388858(void *);
void func_0038BE60(void *, s32);
void func_002B8D34(void);

void func_002B9708(void) {
    Gate *gate = &D_006926F0;
    if (!gate->active) {
        f32 start = 0.0f;
        f32 rate = 0.08f;
        void *p = _Znwj(4);
        func_003885BC(p);
        D_0074069C = p;
        func_0038872C((s32)p, (s32)D_006F7BA8);
        func_002ABCA0(D_006A3318, start, rate);
        func_002B8354(D_006A331C, start, rate);
        gate->active = 1;
    }
    if (func_00388858(D_0074069C)) {
        func_00388780(D_0074069C);
    } else {
        void *p = D_0074069C;
        D_0073FF3A = 0;
        if (p) {
            func_00388608(p);
            _ZdlPv(p);
        }
        func_0038BE60(gate, (s32)func_002B8D34);
    }
}
