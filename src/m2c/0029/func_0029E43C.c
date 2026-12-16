#include "common.h"

typedef struct
{
    void (*callback)(void);
    u8 initialized;
} Task;
typedef struct
{
    u8 pad[8];
    f32 start;
    f32 unused;
    f32 end;
} Gauge;
void func_0027F7FC(s32, int);
void ***func_00281870(void);
s32 func_00281994(void ***);
void func_0028419C(void);
void func_0029DF8C();
void func_002B8354(s32, f32, f32);
void func_0038BE60(Task *, void (*)(void));
void func_00536990(Gauge *, u8);
void func_00536AF0();
void func_00536F1C(s32, u8);
void func_00537CAC(s32, f32);
void func_00539468();
void func_005399F8(s32, f32, f32);
void func_0053A288(s32, f32);
void func_0053A330(s32, f32);
void func_0053A400();
void func_0053A520(s32, f32);
extern u8 D_00649910[];
extern Task D_006925C8;
extern Gauge *D_006925DC;
extern s32 D_006925E0;
extern s32 D_006925E4;
extern s32 D_006925EC;
extern s32 D_00692600;
extern s32 D_00692604;
extern s32 D_00692608;
extern s32 D_006A331C;
extern f32 D_0073FE64;
extern f32 D_0073FE70;
extern f32 D_0073FE74;
extern f32 D_0073FE8C;
extern u8 D_0073FE90;
extern u8 D_0073FE91;
/* matching device: EE float conversion. */
static inline s32 rounded(f32 value)
{
    s32 word;
    asm("cvt.w.s $f1,%1\n\tmfc1 %0,$f1" : "=r"(word) : "f"(value) : "$f1");
    return word;
}

static inline u8 *selection_state(void)
{
    return D_00649910;
}

static inline s32 selection(u8 *base)
{
    s32 index = *(s32 *)(selection_state() + 0x7C);
    return *(s32 *)(base + index * 4 + 0x60);
}

void func_0029E43C(void)
{
    u8 *base;
    if (D_006925C8.initialized == 0)
    {
        base = selection_state() + 0xC;
        D_0073FE8C = 0.16f;
        D_0073FE64 = 0.0f;
        D_0073FE70 = 0.0f;
        D_0073FE74 = 0.0f;
        D_0073FE90 = 1;
        D_0073FE91 = 1;
        func_00539468(D_00692600, selection(base) - 1);
        func_0053A330(D_00692604, 4.0f);
        func_0053A400(D_00692608, selection(base) - 1, 1);
        func_002B8354(D_006A331C, 1.0f, 0.08f);
        D_006925C8.initialized = 1U;
    }
    func_0028419C();
    if (rounded(D_0073FE70 * 1000.0f) == 0x3E8)
    {
        func_0027F7FC(func_00281994(func_00281870()), 1);
        func_0038BE60(&D_006925C8, func_0029DF8C);
    }
    func_00536990(D_006925DC, 0);
    func_00536F1C(D_006925E4, 1);
    func_00536AF0(D_006925E0, 1);
    func_0053A520(D_00692608, D_0073FE70);
    func_0053A288(D_00692604, D_0073FE74);
    func_005399F8(D_00692600, D_0073FE70, D_0073FE70);
    func_00537CAC(D_006925EC, D_0073FE70);
    if (D_0073FE70 > 1.0f)
    {
        D_0073FE70 -= D_0073FE8C;
        D_0073FE90 = 0;
    }
    else if (D_0073FE70 < 1.0f)
    {
        D_0073FE70 += D_0073FE8C;
        D_0073FE90 = 1;
    }
    D_0073FE8C *= 0.92f;
    if (D_0073FE91 != D_0073FE90)
    {
        D_0073FE8C *= 0.56f;
    }
    D_0073FE74 = D_0073FE70;
    int value = D_0073FE90;
    D_0073FE91 = value;
    D_0073FE64 = D_0073FE70;
}
