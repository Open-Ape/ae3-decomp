#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B954(MenuManager *, int, int);
extern void func_0038B048(MenuManager *, int);
extern void func_0038C780(CinemaChoice *);
extern void func_0038C7A0(CinemaChoice *);
extern void func_0038C7B4(CinemaChoice *, int, int, int);
extern void func_0038CB18(CinemaChoice *, s128);
extern void func_0038CB90(CinemaChoice *, int, float);
extern int func_0038CC8C(CinemaChoice *);
extern void func_0038CC98(CinemaChoice *);
extern void func_0038CCB0(CinemaChoice *);
extern void *func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void *func_0038AA78(void *, int);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern void func_0013FFC8(int);
extern void func_00146114(void);
extern void func_0013FEA0(void);
extern int func_0026CC60(void);
extern int func_001256E0(void *);
extern s8 *func_0012FB3C(void *);

extern void func_0013AEB0(void);
extern void func_001560B0(void *);
extern void func_00133D8C(int);

extern char D_00699D38[];
extern u8 D_006326B0;
extern void *D_006A59F8;
extern void *D_006A5AAC;
extern void *D_006A5BA0;
extern CinemaName D_006C9470, D_006C9490;
extern char D_006C94B0[], D_006C8B78[];
extern int D_00730454;
extern int D_00730470;
extern int D_0073068C;
extern u8 D_00730690;
extern int D_00730694;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

typedef struct { s8 pad[0x6C]; s8 seen[0x16]; s8 done; } Save;
static inline u8 phase1(CinemaState *s) { return s->phase == 1; }

static inline u8 skipped(void) {
    if (D_006326B0) {
        return func_0026CC60() ^ 1;
    }
    return 0;
}

void func_0013AB4C(void) {
    CinemaName name;
    register int s4v asm("s4"); /* matching device: s4 kept busy, retail saves it and never uses it */
    __asm__ ("" : "=r"(s4v) : "m"(D_006A5B08)); /* matching device: s4 kept busy */
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        D_00730690 = 0;
        D_0073068C = 0;
        D_00730694 = func_0038AE10(m, 4, 16);
        __builtin_memcpy(key, &D_006C9470, sizeof(*key));
        func_0038B5C0(m, D_00730694, D_006C8B78, D_006C94B0, key);
        func_00125E90(func_00497C90(0), 8);
    }
    cinema();
    if (phase1(cinema())) {
        if (D_006326B0) return;
        if (func_0038AA78(D_00699D38, 0) != (void *)9) {
            
            if (func_001256E0(func_00497C90(0))) {
                Save *save;
                name = D_006C9490;
                func_00362178(&name);
                func_0038B048(m, D_00730694);
                save = (Save *)func_0012FB3C(D_006A5AAC);
                ((Save *)(D_00730470 + (int)save))->seen[0] = 1;
                func_001560B0(D_006A5BA0);
                func_0013296C(cinema(), func_0013AEB0);
                save->done = 1;
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0013273C(D_006A59F8, 0.0f, 0.0f, 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            func_0013296C(cinema(), func_0013AEB0);
        }
        func_00133D8C(D_00730454);
        __asm__ volatile ("" : : "r"(s4v)); /* matching device: s4 kept busy */
    }
}
