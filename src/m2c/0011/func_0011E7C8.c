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
} SaveRequest;

extern MenuManager *D_006A5B08;
extern s8 D_0072C798;
extern char D_00771530[];
extern int D_0072DF84, D_0072DF8C;
extern u8 D_0072EB88;
extern u8 D_0072EB90[];
extern void *D_006A5AAC;
extern CinemaName D_006C5930;
extern char D_006C5498[], D_006C54A0[], D_006C5928[];

extern void func_0038ADB4(MenuManager *);
extern void func_002565D8(void *);
extern void func_00256640(void *);
extern char *func_00118F2C(void);
extern int sprintf(char *, const char *, ...);
extern int strcmp(const char *, const char *);
extern void func_002569E0(void *, char *);
extern s32 func_00256A60(void *, char *, void *, int);
extern void *func_002716BC(void);
extern char *func_003714A0(char *, void *, CinemaName *);
extern void func_0012FB0C(void *, int, u8 *);
extern void func_0012FAC0(void *, int);
extern void func_0012FB50(void *, int);
extern u8 *func_0012FAC8(void *, int);
extern void *func_00498A38(int);
extern void func_0038D0A8(void *, int, float, float, float, float);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0038B048(MenuManager *, int);
extern void *func_00498AB8(int);
extern void func_001237D4(void *);
extern void func_0011EE68(void);
extern void func_0011EC8C(void);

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

void func_0011E7C8(void) {
    char path[256];
    char filename[64];
    char text[32];
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
#ifdef VERSION_SCPS_15096
        sprintf(path, D_006C5498, D_0072DF84 + 10);
#else
        sprintf(path, D_006C5498, func_00118F2C(), D_0072DF84 + 10);
#endif
        func_002569E0(request(), path);
#ifdef VERSION_SCPS_15096
        sprintf(filename, D_006C54A0, D_0072DF84 + 10);
#else
        sprintf(filename, D_006C54A0, func_00118F2C(), D_0072DF84 + 10);
#endif
        func_00256A60(request(), filename, D_0072EB90, 0x100);
        D_0072EB88 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072EB88 = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (request()->result >= 0) {
            u8 *rec = D_0072EB90;
            void *source;
            rec[0x7A] = D_0072DF84;
            source = func_002716BC();
            name = D_006C5930;
            func_003714A0(text, source, &name);
            if (strcmp((char *)rec + 0x44, text) != 0)
                rec[0x6F] = 2;
            func_0012FB0C(D_006A5AAC, D_0072DF84, rec);
        } else {
            u8 *rec;
            func_0012FB50(D_006A5AAC, D_0072DF84);
            rec = func_0012FAC8(D_006A5AAC, D_0072DF84);
            rec[0x7A] = D_0072DF84;
            sprintf((char *)rec + 4, D_006C5928);
            sprintf((char *)rec + 0x44, D_006C5928);
        }
        D_0072DF84++;
        if (D_0072EB88) {
            func_0013296C(cinema(), func_0011EE68);
        } else if (D_0072DF84 >= 20) {
            func_0012FAC0(D_006A5AAC, D_0072DF84);
            func_0038B048(m, D_0072DF8C);
            func_001237D4(func_00498AB8(0));
        } else {
            func_0013296C(cinema(), func_0011EC8C);
        }
    }
}
