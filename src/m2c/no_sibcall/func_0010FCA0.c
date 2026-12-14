#include "common.h"

typedef struct {
    u8 pad[0x24];
    f32 v[8];
} Source;

typedef struct {
    f32 a, d, c, e, f, b, g, h;
} Params;

extern Params D_0072DCD8;
extern u8 D_006BA420[];
s32 func_001C561C(void);
void *func_00246F88(void *, s32);
Source *func_001C55B4(void *, s32);
void func_0010FE38(void);

void func_0010FCA0(void) {
    Source *src = func_001C55B4(func_00246F88(D_006BA420, func_001C561C()), 0);
    D_0072DCD8.a = src->v[0];
    D_0072DCD8.b = src->v[1];
    D_0072DCD8.c = src->v[2];
    D_0072DCD8.d = src->v[3];
    D_0072DCD8.e = src->v[4];
    D_0072DCD8.f = src->v[5];
    D_0072DCD8.g = src->v[6];
    D_0072DCD8.h = src->v[7];
    func_0010FE38();
}
