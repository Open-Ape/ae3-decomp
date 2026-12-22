#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct {
    char pad[0x10];
    u8 complete;
    char gap[0xF];
    int result;
    int reserved;
    int count;
    int unknown[2];
    int mode;
} SaveRequest;

extern MenuManager *D_006A5B08;
extern s8 D_0072C798;
extern char D_00771530[];
extern int D_0072DF84, D_0072DF8C;
extern u8 D_0072E240;
extern char D_0072E248[];
extern char D_0072DFC0[];
extern char D_0072DFE0[][64];
extern char D_006C5498[], D_006C54A0[], D_006C54A8[];

extern void func_0038ADB4(MenuManager *);
extern void func_002565D8(void *);
extern void func_00256640(void *);
extern char *func_00118F2C(void);
extern int sprintf(char *, const char *, ...);
extern int strcmp(const char *, const char *);
extern void func_002569E0(void *, char *);
extern s32 func_00256BF8(void *, char *, s32, s32, void *);
extern void *func_00498A38(int);
extern void func_0038D0A8(void *, int, float, float, float, float);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0038B048(MenuManager *, int);
extern void *func_00498AB8(int);
extern void func_001237D4(void *);
extern void func_0011A8FC(void);
extern void func_0011A480(void);
extern void func_0011A2A4(void);

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

static inline void ensure_request(void) {
    if (!D_0072C798) {
        func_002565D8(D_00771530);
        D_0072C798 = 1;
    }
}

static inline SaveRequest *request(void) {
    ensure_request();
    return (SaveRequest *)D_00771530;
}

static inline void setup(void) {
    ensure_request();
    func_00256640(D_00771530);
}

static inline void next_slot(void) {
    D_0072DF84++;
    if (D_0072DF84 >= 20) {
        func_0013296C(cinema(), func_0011A480);
    } else {
        func_0013296C(cinema(), func_0011A2A4);
    }
}

void func_00119D64(void) {
    char path[256];
    MenuManager *m = manager();
    if (start(cinema())) {
#ifdef VERSION_SCPS_15096
        sprintf(path, D_006C5498, D_0072DF84 + 10);
#else
        sprintf(path, D_006C5498, func_00118F2C(), D_0072DF84 + 10);
#endif
        func_002569E0(request(), path);
#ifdef VERSION_SCPS_15096
        sprintf(D_0072E248, D_006C54A0, D_0072DF84 + 10);
#else
        sprintf(D_0072E248, D_006C54A0, func_00118F2C(), D_0072DF84 + 10);
#endif
        func_00256BF8(request(), D_006C54A8, 0, 10, D_0072DFC0);
        D_0072E240 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072E240 = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072E240) {
            func_0013296C(cinema(), func_0011A8FC);
        } else if (request()->result == 6) {
            u8 found;
            {
                /* matching device: retail starts the flag from a zero in t5 (move t5,zero / move s3,t5) */
                register int none asm("t5") = 0;
                found = none;
            }
            int i;
            for (i = 0; i < request()->result; i++) {
                if ((strcmp(D_0072E248, D_0072DFE0[i]) == 0) & (*(int *)(D_0072DFE0[i] - 0x10) != 0x100))
                    found = 1;
            }
            D_0072DF84++;
            if (found) {
                if (D_0072DF84 >= 20) {
                    func_0013296C(cinema(), func_0011A480);
                } else {
                    func_0013296C(cinema(), func_0011A2A4);
                }
            } else {
                func_0038B048(m, D_0072DF8C);
                func_001237D4(func_00498AB8(0));
            }
        } else if (request()->mode != 2) {
            next_slot();
        } else {
            next_slot();
        }
    }
}
