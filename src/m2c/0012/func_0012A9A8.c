#include "cinema_state.h"

typedef struct { s128 low, high; } CinemaName;

extern void *D_006A5AAC;
s32 func_0012FB3C(void *);
void func_0026CD6C(f32);
void func_0026CCF0(f32);
s32 func_0026CC60(void);
void func_001309FC(void *, int);
void func_00130BE8(void *);
void func_001329F4(CinemaState *, int);
void func_0013296C(CinemaState *, void (*)(void));
s32 *func_002716BC(void);
s32 func_003713F8(void *, const CinemaName *);
s32 func_001301FC(void *);
void func_0012BCB8(void);
void func_00129340(void);
#include "m2c_ee_packed.h"

extern void *D_006A5AA8;
extern s8 D_0072F200;
extern s32 D_0072F208, D_0072F210;
extern u8 D_0072F20C, D_0072F214;
extern CinemaName D_006C68D0;
extern const char D_006C68F0[];

s32 func_001E8D68(const char *, const char *);
s32 func_003704E8(s32);
void func_001E744C(void *, s32);
void func_001E7464(void *, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, s128);
#else
void func_001E7614(void *, s128, u8);
#endif
void func_00130268(void *, const char *);
void func_00131870(void *, int);
void func_00130C98(void *);
int func_00131920(void *);
s32 func_0037052C(s32);
void func_001F0268(void *);
void func_0012AE14(void);

static inline void clear_title(void)
{
    if (func_0037052C(D_0072F208) & 0xff)
        func_001F0268((void *)func_003704E8(D_0072F208));
}

void func_0012A9A8(void)
{
    CinemaName key;

    if (!D_0072F200) {
        D_0072F200 = 1;
        D_0072F208 = 0;
    }
    if (start(cinema())) {
        char *record = (char *)func_0012FB3C(D_006A5AAC);
        char *title = record + 4;
        s128 xy, zw, position;
        D_0072F208 = func_001E8D68(D_006C68F0, title);
        func_001E744C((void *)func_003704E8(D_0072F208), 1);
        func_001E7464((void *)func_003704E8(D_0072F208), 1);
        /* matching device: load the y component before x */
        __asm__("ppacw %0,%2,%1" : "=r"(xy) : "r"(256.0f), "r"(224.0f));
        zw = m2c_ee_ppacw_bits(1.0f, 1.0f);
        position = m2c_ee_ppacw(zw, xy);
#ifdef VERSION_SCPS_15096
        func_001E7614((void *)func_003704E8(D_0072F208), position);
#else
        func_001E7614((void *)func_003704E8(D_0072F208), position, 0);
#endif
        if (!record[0x6f])
            func_00130268(D_006A5AAC, title);
        func_001329F4(cinema(), 0);
        func_00131870(D_006A5AA8, (*(s8 **)((char *)D_006A5AAC + 0xc))[0x70]);
        D_0072F20C = 0;
        func_00130C98(D_006A5AAC);
        D_0072F210 = 0;
        D_0072F214 = 0;
    }
    if (in_phase(cinema(), 0)) {
        if (func_00131920(D_006A5AA8)) {
            func_0026CD6C(0.5f);
            D_0072F20C = 1;
        }
    }
    cinema();
    cinema();
    if (in_phase(cinema(), 3) && D_0072F20C && !func_0026CC60()) {
        if (D_0072F214) {
            s32 *table;
            clear_title();
            table = func_002716BC();
            key.low = D_006C68D0.low;
            key.high = D_006C68D0.high;
            if ((!func_003713F8(table, &key)) & (func_001301FC(D_006A5AAC) >= 20))
                func_0013296C(cinema(), func_0012BCB8);
            else {
                func_0013296C(cinema(), func_00129340);
                func_001329F4(cinema(), 1);
            }
            func_001309FC(D_006A5AAC, 99);
            func_00130BE8(D_006A5AAC);
        } else if (D_0072F210++ >= 60) {
            clear_title();
            func_0026CCF0(0.5f);
            func_0013296C(cinema(), func_0012AE14);
        }
    }
}
