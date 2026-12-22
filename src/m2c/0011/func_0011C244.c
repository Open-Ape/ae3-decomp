#include "cinema_state.h"

/* Request fields are inferred from the status checks and record offsets. */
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
extern u8 D_0072E688;
extern u8 D_0072E690[];
extern u8 D_0072E298;
extern int D_0072DF88;
extern void *D_006A5AAC;
extern CinemaName D_006C5720, D_006C5740, D_006C5760;
extern char D_006C5498[], D_006C54A0[], D_006C5718[], D_006C53B0[], D_006C5780[];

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
extern void *func_00498A38(int);
extern void func_0038D0A8(void *, int, float, float, float, float);
extern void func_0013296C(CinemaState *, void (*)(void));
typedef struct { u8 pad[0x15]; u8 unk15; } Progress;
extern Progress *func_00498AB8(int);
extern void func_0011B638(void);
extern void func_0011C82C(void);
extern void func_0011CB3C(void);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B954(MenuManager *, int, int);

/* matching device: keep the conditional allocation ahead of the phase tests. */
static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

/* matching device: repeat the initialization guard at each request access. */
static inline void ensure_request(void) {
    if (!D_0072C798) {
        func_002565D8(D_00771530);
        D_0072C798 = 1;
    }
}

/* matching device: take the request address after checking initialization. */
static inline SaveRequest *request(void) {
    ensure_request();
    return (SaveRequest *)D_00771530;
}

/* matching device: pass the initialized request directly to the phase-zero call. */
static inline void setup(void) {
    ensure_request();
    func_00256640(D_00771530);
}

void func_0011C244(void) {
    CinemaName name;
    char path[256];
    char filename[64];
    CinemaName text;
    MenuManager *m = manager();
    if (start(cinema())) {
        if (!D_0072E298) {
            CinemaName *ptr = &name;
            *ptr = D_006C5720;

            func_0038B5C0(m, D_0072DF8C, D_006C53B0, D_006C5780, ptr);
            func_0038B954(m, D_0072DF8C, 1);

            D_0072E298 = 1;
        }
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
        func_00256A60(request(), filename, D_0072E690, 0x100);
        D_0072E688 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072E688 = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (request()->result >= 0) {
            u8 *rec = D_0072E690;
            void *source;
            {
                void *owner = D_006A5AAC;
                int slot = D_0072DF88;
                rec[0x7A] = D_0072DF84;
                func_0012FB0C(owner, slot, rec);
            }
            if (func_00498AB8(0)->unk15) {
                source = func_002716BC();
                text = D_006C5740;
                func_003714A0((char *)&name, source, &text);
                if (strcmp((char *)rec + 0x44, (char *)&name) == 0) {
                    if ((s8)rec[0x7A] + 10 != *(int *)(rec + 0xFC)) {
                        void *owner = D_006A5AAC;
                        rec[0x6F] = 4;
                        /* matching device: end the lifetime of the cached record address. */
                        __asm__("" : "+r"(rec));
                        func_0012FB0C(owner, D_0072DF88, D_0072E690);
                    }
                    D_0072DF88++;
                }
            } else {
                source = func_002716BC();
                name = D_006C5760;
                func_003714A0((char *)&text, source, &name);
                if (strcmp((char *)rec + 0x44, (char *)&text) != 0) {
                    u8 code = 2;
                    void *owner = D_006A5AAC;
                    D_0072E690[0x6F] = code;
                    func_0012FB0C(owner, D_0072DF88, rec);
                }
                if ((s8)rec[0x7A] + 10 != *(int *)(rec + 0xFC)) {
                    void *owner = D_006A5AAC;
                    D_0072E690[0x6F] = 4;
                    func_0012FB0C(owner, D_0072DF88, rec);
                }
                D_0072DF88++;
            }
        } else {
            char *text0 = (char *)D_0072E690 + 4;
            void *owner;
            sprintf(text0, D_006C5718);
            sprintf(text0 + 0x40, D_006C5718);
            *(s16 *)(text0 + 0x60) = -1;
            text0[0x6B] = 4;
            *(s16 *)(text0 + 0x62) = -1;
            *(s16 *)(text0 + 0x64) = -1;
            owner = D_006A5AAC;
            *(s16 *)(text0 + 0x66) = -1;
            func_0012FB0C(owner, D_0072DF88, D_0072E690);
            D_0072DF88++;
        }
        D_0072DF84++;
        if (D_0072E688) {
            func_0013296C(cinema(), func_0011B638);
        } else if (D_0072DF84 >= 20) {
            func_0013296C(cinema(), func_0011CB3C);
            func_0012FAC0(D_006A5AAC, D_0072DF88);
        } else {
            func_0013296C(cinema(), func_0011C82C);
        }
    }
}
