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

extern MenuManager *windowManager;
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
extern void *filmEffect_getInstance(int);
extern void FilmEffect_drawColor(void *, int, float, float, float, float);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
typedef struct { u8 pad[0x15]; u8 unk15; } Progress;
extern Progress *filmSave_getInstance(int);
extern void filmSave_showListReadFailed(void);
extern void filmSave_waitBeforeNextFolder(void);
extern void filmSave_showLoaded(void);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_setTextStays(MenuManager *, int, int);

/* matching device: keep the conditional allocation ahead of the phase tests. */
static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* matching device: repeat the initialization guard at each request access. */
static inline void ensure_request(void) {
    if (!D_0072C798) {
        MemoryCard_construct(D_00771530);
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
    MemoryCard_update(D_00771530);
}

/* Reads the record of one film and puts it into the list; the studio lists only films of the player, the theater marks
 * those of others. */
void filmSave_readListRecord(void) {
    CinemaName name;
    char path[256];
    char filename[64];
    CinemaName text;
    MenuManager *m = manager();
    if (start(cinema())) {
        if (!D_0072E298) {
            CinemaName *ptr = &name;
            *ptr = D_006C5720;

            WindowManager_showMessage(m, D_0072DF8C, D_006C53B0, D_006C5780, ptr);
            WindowManager_setTextStays(m, D_0072DF8C, 1);

            D_0072E298 = 1;
        }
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
        MemoryCard_read(request(), filename, D_0072E690, 0x100);
        D_0072E688 = 0;
    }
    if (in_phase(cinema(), 0)) {
        setup();
        if (request()->mode != 2 || request()->count)
            D_0072E688 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (request()->result >= 0) {
            u8 *rec = D_0072E690;
            void *source;
            {
                void *owner = D_006A5AAC;
                int slot = D_0072DF88;
                rec[0x7A] = D_0072DF84;
                FilmList_setFilm(owner, slot, rec);
            }
            if (filmSave_getInstance(0)->unk15) {
                source = getGameValues();
                text = D_006C5740;
                Variables_getText((char *)&name, source, &text);
                if (strcmp((char *)rec + 0x44, (char *)&name) == 0) {
                    if ((s8)rec[0x7A] + 10 != *(int *)(rec + 0xFC)) {
                        void *owner = D_006A5AAC;
                        rec[0x6F] = 4;
                        /* matching device: end the lifetime of the cached record address. */
                        __asm__("" : "+r"(rec));
                        FilmList_setFilm(owner, D_0072DF88, D_0072E690);
                    }
                    D_0072DF88++;
                }
            } else {
                source = getGameValues();
                name = D_006C5760;
                Variables_getText((char *)&text, source, &name);
                if (strcmp((char *)rec + 0x44, (char *)&text) != 0) {
                    u8 code = 2;
                    void *owner = D_006A5AAC;
                    D_0072E690[0x6F] = code;
                    FilmList_setFilm(owner, D_0072DF88, rec);
                }
                if ((s8)rec[0x7A] + 10 != *(int *)(rec + 0xFC)) {
                    void *owner = D_006A5AAC;
                    D_0072E690[0x6F] = 4;
                    FilmList_setFilm(owner, D_0072DF88, rec);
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
            FilmList_setFilm(owner, D_0072DF88, D_0072E690);
            D_0072DF88++;
        }
        D_0072DF84++;
        if (D_0072E688) {
            CinemaState_setNext(cinema(), filmSave_showListReadFailed);
        } else if (D_0072DF84 >= 20) {
            CinemaState_setNext(cinema(), filmSave_showLoaded);
            FilmList_setCount(D_006A5AAC, D_0072DF88);
        } else {
            CinemaState_setNext(cinema(), filmSave_waitBeforeNextFolder);
        }
    }
}
