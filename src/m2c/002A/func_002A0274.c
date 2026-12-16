extern void func_0029FE18(void);
#include "common.h"
#include "m2c_macros.h"
typedef struct { void (*callback)(void); u8 initialized; } Task;
typedef struct { u8 pad[8]; f32 start, unused, end; } Gauge;

void func_0028419C(void);
void func_0029EC68(void);
void func_0038BE60(Task *, void (*)(void));
f32 func_0038BEB0(Task *, f32, f32, f32);
f32 func_0038BEC8(Task *, f32, f32, f32);
void func_00536990(Gauge *, u8);
void func_00536F1C(s32, u8);
void func_00537CAC(s32, f32);
void func_00537FDC(void *, f32, f32);
void func_0029E43C(void);
void func_0029F39C(void);
extern Task D_006925C8;
extern Gauge *D_006925DC;
extern s32 D_006925E4;
extern s32 D_006925EC;
extern void *D_006925F0;
extern f32 D_0073FEAC;
extern f32 D_0073FEB0;
extern f32 D_0073FEB4;

void func_002A0274(void)
{

    if (D_006925C8.initialized == 0) {
        D_0073FEB0 = 1.0f;
        /* matching device: preserve the neighboring load and store order. */
        __asm__ volatile("" ::: "memory");
        D_0073FEAC = 1.0f;
        D_0073FEB4 = 0.0f;
        D_006925C8.initialized = 1U;
    }
    func_0028419C();
    func_00536990(D_006925DC, 0);
    func_00536F1C(D_006925E4, 0);
    func_00537CAC(D_006925EC, D_0073FEAC);
    func_00537FDC(D_006925F0, D_0073FEAC, D_0073FEAC);
    D_0073FEB4 = func_0038BEB0(&D_006925C8, D_0073FEB4, 0.08f, 1.0f);
    D_0073FEAC = func_0038BEC8(&D_006925C8, D_0073FEAC, 0.08f, 0);
    D_0073FEB0 = func_0038BEC8(&D_006925C8, D_0073FEB0, 0.08f, 0);
    if (D_0073FEB4 >= 1.0f) {
        switch (M2C_FIELD(D_006925F0, s32 *, 0x20)) {
        case 1: func_0038BE60(&D_006925C8, func_0029FE18); break;
        case 2: func_0038BE60(&D_006925C8, func_0029EC68); break;
        case 3: func_0038BE60(&D_006925C8, func_0029F39C); break;
        case 4: func_0038BE60(&D_006925C8, func_0029E43C); break;
        }
    }
}
