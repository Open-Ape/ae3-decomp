#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

typedef struct {
    char pad[0x10];
    u8 complete;
    char gap[0xF];
    int result;
    int reserved;
    int count;
    int unknown[2];
    int mode;
    int unknown38;
    int limit;
    int unknown40;
    int available;
} SaveRequest;

extern MenuManager *D_006A5B08;
extern int D_0072DF8C;
extern char D_006C53B0[], D_006C53C0[];
extern CinemaName D_006C5390;
extern s8 D_0072C798;
extern char D_00771530[];
extern int D_0072DF84, D_0072DF94;
extern u8 D_0072DF98;
extern void func_0038ADB4(MenuManager *);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B954(MenuManager *, int, int);
extern void func_0038B048(MenuManager *, int);
extern void *func_00498A38(int);
extern void *func_00498AB8(int);
extern void func_0038D0A8(void *, int, float, float, float, float);
extern void func_001237D4(void *);
extern void func_002565D8(void *);
extern void func_00256640(void *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_001198E8(void);
extern void func_00119D64(void);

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

static inline void setup(void) {
    ensure_request();
    func_00256640(D_00771530);
}

static inline SaveRequest *request(void) {
    ensure_request();
    return (SaveRequest *)D_00771530;
}

static inline void close_text(MenuManager *m) {
    func_0038B048(m, D_0072DF8C);
    func_001237D4(func_00498AB8(0));
}

void func_00119500(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C5390;
        func_0038B5C0(m, D_0072DF8C, D_006C53B0, D_006C53C0, name);
        func_0038B954(m, D_0072DF8C, 1);
        D_0072DF98 = 0;
        D_0072DF94 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode == 2 && request()->count)
            D_0072DF98 = 1;
    }
    cinema();
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072DF94++ >= 60) {
        if (D_0072DF98) {
            func_0013296C(cinema(), func_001198E8);
        } else if (request()->mode != 2) {
            func_0013296C(cinema(), func_001198E8);
        } else if (!({ int a = request()->available; __asm__ volatile(""); /* matching device: barrier */ a; })) {
            close_text(m);
        } else if (request()->limit < 0x9D) {
            D_0072DF84 = 0;
            func_0013296C(cinema(), func_00119D64);
        } else {
            close_text(m);
        }
    }
}
