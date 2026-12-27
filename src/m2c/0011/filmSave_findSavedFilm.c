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

extern MenuManager *windowManager;
extern s8 D_0072C798;
extern char D_00771530[];
extern int D_0072DF84, D_0072DF8C;
extern u8 D_0072E240;
extern char D_0072E248[];
extern char D_0072DFC0[];
extern char D_0072DFE0[][64];
extern char D_006C5498[], D_006C54A0[], D_006C54A8[];

extern void WindowManager_construct(MenuManager *);
extern void MemoryCard_construct(void *);
extern void MemoryCard_update(void *);
extern char *filmSave_getProductCode(void);
extern int sprintf(char *, const char *, ...);
extern int strcmp(const char *, const char *);
extern void MemoryCard_setFolder(void *, char *);
extern s32 MemoryCard_list(void *, char *, s32, s32, void *);
extern void *filmEffect_getInstance(int);
extern void FilmEffect_drawColor(void *, int, float, float, float, float);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void WindowManager_close(MenuManager *, int);
extern void *filmSave_getInstance(int);
extern void FilmSave_succeed(void *);
extern void filmSave_showEntryCheckInterrupted(void);
extern void filmSave_askEnterWithoutSpace(void);
extern void filmSave_waitBeforeNextFind(void);

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline void ensure_request(void) {
    if (!D_0072C798) {
        MemoryCard_construct(D_00771530);
        D_0072C798 = 1;
    }
}

static inline SaveRequest *request(void) {
    ensure_request();
    return (SaveRequest *)D_00771530;
}

static inline void setup(void) {
    ensure_request();
    MemoryCard_update(D_00771530);
}

static inline void next_slot(void) {
    D_0072DF84++;
    if (D_0072DF84 >= 20) {
        CinemaState_setNext(cinema(), filmSave_askEnterWithoutSpace);
    } else {
        CinemaState_setNext(cinema(), filmSave_waitBeforeNextFind);
    }
}

/* Looks whether the card has at least one film that could be overwritten; if so, the missing free space does not matter. */
void filmSave_findSavedFilm(void) {
    char path[256];
    MenuManager *m = manager();
    if (start(cinema())) {
#ifdef VERSION_SCPS_15096
        sprintf(path, D_006C5498, D_0072DF84 + 10);
#else
        sprintf(path, D_006C5498, filmSave_getProductCode(), D_0072DF84 + 10);
#endif
        MemoryCard_setFolder(request(), path);
#ifdef VERSION_SCPS_15096
        sprintf(D_0072E248, D_006C54A0, D_0072DF84 + 10);
#else
        sprintf(D_0072E248, D_006C54A0, filmSave_getProductCode(), D_0072DF84 + 10);
#endif
        MemoryCard_list(request(), D_006C54A8, 0, 10, D_0072DFC0);
        D_0072E240 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072E240 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072E240) {
            CinemaState_setNext(cinema(), filmSave_showEntryCheckInterrupted);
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
                    CinemaState_setNext(cinema(), filmSave_askEnterWithoutSpace);
                } else {
                    CinemaState_setNext(cinema(), filmSave_waitBeforeNextFind);
                }
            } else {
                WindowManager_close(m, D_0072DF8C);
                FilmSave_succeed(filmSave_getInstance(0));
            }
        } else if (request()->mode != 2) {
            next_slot();
        } else {
            next_slot();
        }
    }
}
