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

extern MenuManager *windowManager;
extern int D_0072DF8C;
extern char D_006C53B0[], D_006C53C0[];
extern CinemaName D_006C5390;
extern s8 D_0072C798;
extern char D_00771530[];
extern int D_0072DF84, D_0072DF94;
extern u8 D_0072DF98;
extern void WindowManager_construct(MenuManager *);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_setTextStays(MenuManager *, int, int);
extern void WindowManager_close(MenuManager *, int);
extern void *filmEffect_getInstance(int);
extern void *filmSave_getInstance(int);
extern void FilmEffect_drawColor(void *, int, float, float, float, float);
extern void FilmSave_succeed(void *);
extern void MemoryCard_construct(void *);
extern void MemoryCard_update(void *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void filmSave_askEnterWithoutCard(void);
extern void filmSave_findSavedFilm(void);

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

static inline void setup(void) {
    ensure_request();
    MemoryCard_update(D_00771530);
}

static inline SaveRequest *request(void) {
    ensure_request();
    return (SaveRequest *)D_00771530;
}

static inline void close_text(MenuManager *m) {
    WindowManager_close(m, D_0072DF8C);
    FilmSave_succeed(filmSave_getInstance(0));
}

/* Checks the memory card at the entry: goes on with enough space or an unformatted card, asks without a card, looks
 * for saved films on a full one. */
void filmSave_checkCardAtEntry(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        *name = D_006C5390;
        WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, D_006C53C0, name);
        WindowManager_setTextStays(m, D_0072DF8C, 1);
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
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && D_0072DF94++ >= 60) {
        if (D_0072DF98) {
            CinemaState_setNext(cinema(), filmSave_askEnterWithoutCard);
        } else if (request()->mode != 2) {
            CinemaState_setNext(cinema(), filmSave_askEnterWithoutCard);
        } else if (!({ int a = request()->available; __asm__ volatile(""); /* matching device: barrier */ a; })) {
            close_text(m);
        } else if (request()->limit < 0x9D) {
            D_0072DF84 = 0;
            CinemaState_setNext(cinema(), filmSave_findSavedFilm);
        } else {
            close_text(m);
        }
    }
}
