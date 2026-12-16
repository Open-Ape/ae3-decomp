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

extern int D_0072F218;
extern u8 D_0072F21C;
extern char D_00699D38[];
extern CinemaName D_006C6900, D_006C6920;
void func_001305AC(void *);
int func_001306F0(void *);
void func_00130944(void *);
s32 **func_00497C90(int);
s32 func_001256E0(void *);
void *func_0038AA78(void *, int);
s32 func_00362178(const CinemaName *);
void func_0012B214(void);

void func_0012AE14(void)
{
    CinemaName key;

    if (start(cinema())) {
        func_001305AC(D_006A5AAC);
        func_0026CD6C(0.3f);
        D_0072F218 = -1;
        func_001309FC(D_006A5AAC, ((s8 *)func_0012FB3C(D_006A5AAC))[0x71]);
        func_00130BE8(D_006A5AAC);
        func_001329F4(cinema(), 1);
        D_0072F21C = 0;
    }
    cinema();
    if (in_phase(cinema(), 1) && D_0072F218 == -1) {
        /* matching device: separate pad addressing from saving the pressed state. */
        int pressed = func_001256E0(func_00497C90(0));
        char *pad = D_00699D38;
        while (0) {}
        __asm__("" : "+r"(pad) : "r"(pressed));
        if (func_0038AA78(pad, 0) == (void *)9 || pressed) {
            f32 fade = 0.3f;
            D_0072F218 = 0;
            /* matching device: make the fade available before setting the skip flag */
            __asm__("" : "+f"(fade) : : "memory");
            D_0072F21C = 1;
            func_0026CCF0(fade);
            key.low = D_006C6900.low;
            key.high = D_006C6900.high;
            func_00362178(&key);
        }
    }
    cinema();
    if (in_phase(cinema(), 3)) {
        if (D_0072F218 == -1) {
            if (func_001306F0(D_006A5AAC)) {
                func_0026CCF0(0.3f);
                D_0072F218 = 0;
            }
        } else if (D_0072F21C) {
            func_001306F0(D_006A5AAC);
            if (!func_0026CC60()) {
                s32 *table;
                func_00130944(D_006A5AAC);
                table = func_002716BC();
                key.low = D_006C6920.low;
                key.high = D_006C6920.high;
                if ((!func_003713F8(table, &key)) & (func_001301FC(D_006A5AAC) >= 20))
                    func_0013296C(cinema(), func_0012BCB8);
                else
                    func_0013296C(cinema(), func_00129340);
                func_001329F4(cinema(), 1);
                func_001309FC(D_006A5AAC, 99);
                func_00130BE8(D_006A5AAC);
            }
        } else {
            func_001306F0(D_006A5AAC);
            if (!func_0026CC60()) {
                func_00130944(D_006A5AAC);
                func_0013296C(cinema(), func_0012B214);
            }
        }
    }
}
