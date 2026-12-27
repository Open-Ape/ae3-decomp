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

extern MenuManager *windowManager;
extern s8 D_0072C798;
extern char D_00771530[];
extern int D_0072DF84, D_0072DF8C;
extern u8 D_0072EB88;
extern u8 D_0072EB90[];
extern void *D_006A5AAC;
extern CinemaName D_006C5930;
extern char D_006C5498[], D_006C54A0[], D_006C5928[];

extern void WindowManager_construct(MenuManager *);
extern void MemoryCard_construct(void *);
extern void MemoryCard_update(void *);
extern char *filmSave_getProductCode(void);
extern int sprintf(char *, const char *, ...);
extern int strcmp(const char *, const char *);
extern void MemoryCard_setFolder(void *, char *);
extern s32 MemoryCard_read(void *, char *, void *, int);
extern void *getGameValues(void);
extern char *Variables_getText(char *, void *, CinemaName *);
extern void FilmList_setFilm(void *, int, u8 *);
extern void FilmList_setCount(void *, int);
extern void FilmList_resetFilm(void *, int);
extern u8 *FilmList_getFilm(void *, int);
extern void *filmEffect_getInstance(int);
extern void FilmEffect_drawColor(void *, int, float, float, float, float);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void WindowManager_close(MenuManager *, int);
extern void *filmSave_getInstance(int);
extern void FilmSave_succeed(void *);
extern void filmSave_showSlotsInterrupted(void);
extern void filmSave_waitBeforeNextSlot(void);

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

/* Reads the record of the film in one of the 20 places, so that the player sees what would be overwritten. */
void filmSave_readSlotRecord(void) {
    char path[256];
    char filename[64];
    char text[32];
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
#ifdef VERSION_SCPS_15096
        sprintf(path, D_006C5498, D_0072DF84 + 10);
#else
        sprintf(path, D_006C5498, filmSave_getProductCode(), D_0072DF84 + 10);
#endif
        MemoryCard_setFolder(request(), path);
#ifdef VERSION_SCPS_15096
        sprintf(filename, D_006C54A0, D_0072DF84 + 10);
#else
        sprintf(filename, D_006C54A0, filmSave_getProductCode(), D_0072DF84 + 10);
#endif
        MemoryCard_read(request(), filename, D_0072EB90, 0x100);
        D_0072EB88 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072EB88 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (request()->result >= 0) {
            u8 *rec = D_0072EB90;
            void *source;
            rec[0x7A] = D_0072DF84;
            source = getGameValues();
            name = D_006C5930;
            Variables_getText(text, source, &name);
            if (strcmp((char *)rec + 0x44, text) != 0)
                rec[0x6F] = 2;
            FilmList_setFilm(D_006A5AAC, D_0072DF84, rec);
        } else {
            u8 *rec;
            FilmList_resetFilm(D_006A5AAC, D_0072DF84);
            rec = FilmList_getFilm(D_006A5AAC, D_0072DF84);
            rec[0x7A] = D_0072DF84;
            sprintf((char *)rec + 4, D_006C5928);
            sprintf((char *)rec + 0x44, D_006C5928);
        }
        D_0072DF84++;
        if (D_0072EB88) {
            CinemaState_setNext(cinema(), filmSave_showSlotsInterrupted);
        } else if (D_0072DF84 >= 20) {
            FilmList_setCount(D_006A5AAC, D_0072DF84);
            WindowManager_close(m, D_0072DF8C);
            FilmSave_succeed(filmSave_getInstance(0));
        } else {
            CinemaState_setNext(cinema(), filmSave_waitBeforeNextSlot);
        }
    }
}
