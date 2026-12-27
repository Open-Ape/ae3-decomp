#include "cinema_state.h"
#include <stdio.h>
#include <string.h>

/* Request and directory fields are inferred from the status tests and file scan. */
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
typedef struct { u8 pad[16]; s32 size; u8 gap[12]; char name[32]; } DirectoryEntry;

extern MenuManager *windowManager;
extern s8 D_0072C798;
extern char D_00771530[];
extern int D_0072DF84, D_0072DF8C;
extern u8 D_0072EB40;
extern char D_0072EB48[];
extern DirectoryEntry D_0072E8C0[10];
extern char D_006C5498[], D_006C54A0[], D_006C54A8[];

extern void WindowManager_construct(MenuManager *);
extern void MemoryCard_construct(void *);
extern void MemoryCard_update(void *);
extern char *filmSave_getProductCode(void);
extern void MemoryCard_setFolder(void *, char *);
extern s32 MemoryCard_list(void *, char *, s32, s32, void *);
extern void *filmEffect_getInstance(int);
extern void FilmEffect_drawColor(void *, int, float, float, float, float);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void WindowManager_close(MenuManager *, int);
extern void *filmSave_getInstance(int);
extern void FilmSave_succeed(void *);
extern void *D_006A5AAC;
extern char D_006C5718[];
extern void FilmList_setCount(void *, int);
extern void FilmList_setFilm(void *, int, u8 *);
extern u8 D_0072E7B0[];
extern char D_006C5928[];
extern void FilmList_resetFilm(void *, int);
extern u8 *FilmList_getFilm(void *, int);
extern void filmSave_showSlotsInterrupted(void);
extern void filmSave_waitBeforeNextSlot(void);
extern void filmSave_readSlotRecord(void);

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline SaveRequest *request(void) {
    if (!D_0072C798) {
        MemoryCard_construct(D_00771530);
        D_0072C798 = 1;
    }
    return (SaveRequest *)D_00771530;
}

static inline void close_menu(MenuManager *m) {
    FilmList_setCount(D_006A5AAC, D_0072DF84);
    WindowManager_close(m, D_0072DF8C);
    FilmSave_succeed(filmSave_getInstance(0));
}

/* Looks at one of the 20 places on the memory card and notes whether it is empty, broken or has a film, which is read
 * next. */
void filmSave_checkSlotFolder(void) {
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
        sprintf(D_0072EB48, D_006C54A0, D_0072DF84 + 10);
#else
        sprintf(D_0072EB48, D_006C54A0, filmSave_getProductCode(), D_0072DF84 + 10);
#endif
        MemoryCard_list(request(), D_006C54A8, 0, 10, D_0072E8C0);
        D_0072EB40 = 0;
    }
    if (in_phase(cinema(), 0)) {
        MemoryCard_update(request());
        if (request()->mode != 2 || request()->count)
            D_0072EB40 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (D_0072EB40) {
            CinemaState_setNext(cinema(), filmSave_showSlotsInterrupted);
        } else if (request()->result == 6) {
            u8 found;
            {
                /* matching device: stage the flag before it becomes live across the loop. */
                register int none asm("t7") = 0;
                found = none;
            }
            int i;
            for (i = 0; i < request()->result; i++) {
                /* matching device: test the size even when the name differs. */
                if ((strcmp(D_0072EB48, D_0072E8C0[i].name) == 0) &
                    (D_0072E8C0[i].size != 0x100)) {
                    char *text = (char *)D_0072E7B0 + 4;
                    void *owner;
                    sprintf(text, D_006C5718);
                    sprintf(text + 0x40, D_006C5718);
                    owner = D_006A5AAC;
                    *(s16 *)(text + 0x60) = -1;
                    *(s16 *)(text + 0x62) = -1;
                    text[0x6B] = 4;
                    *(s16 *)(text + 0x64) = -1;
                    *(s16 *)(text + 0x66) = -1;
                    text[0x76] = D_0072DF84;
                    found = 1;
                    FilmList_setFilm(owner, D_0072DF84, D_0072E7B0);
                    D_0072DF84++;
                }
            }
            if (found) {
                if (D_0072DF84 >= 20) {
                    close_menu(m);
                } else {
                    /* matching device: share the state lookup across the three paths. */
next_slot:
                    CinemaState_setNext(cinema(), filmSave_waitBeforeNextSlot);
                }
            } else {
                CinemaState_setNext(cinema(), filmSave_readSlotRecord);
            }
#ifdef VERSION_SCPS_15096
        } else if (request()->result >= 0) {
#else
        } else if ((request()->result >= 0) | (request()->result == -6)) {
            /* matching device: the bitwise OR keeps both request guards. */
#endif
            char *text = (char *)D_0072E7B0 + 4;
            void *owner;
            sprintf(text, D_006C5718);
            sprintf(text + 0x40, D_006C5718);
            s32 blank = -1;
            text[0x76] = D_0072DF84;
            s32 slot = D_0072DF84;
            /* matching device: write the slot byte before clearing the four halfwords. */
            asm("" : "+r"(blank) : "m"(text[0x76]));
            owner = D_006A5AAC;
            *(s16 *)(text + 0x60) = blank;
            *(s16 *)(text + 0x62) = blank;
            text[0x6B] = 4;
            *(s16 *)(text + 0x64) = blank;
            *(s16 *)(text + 0x66) = blank;
            FilmList_setFilm(owner, slot, D_0072E7B0);
            D_0072DF84++;
            if (D_0072DF84 >= 20) {
                close_menu(m);
            } else {
                goto next_slot;
            }
        } else {
            u8 *rec;
            FilmList_resetFilm(D_006A5AAC, D_0072DF84);
            rec = FilmList_getFilm(D_006A5AAC, D_0072DF84);
            rec[0x7A] = D_0072DF84;
            sprintf((char *)rec + 4, D_006C5928);
            sprintf((char *)rec + 0x44, D_006C5928);
            D_0072DF84++;
            if (D_0072DF84 >= 20) {
                close_menu(m);
            } else {
                goto next_slot;
            }
        }
    }
}
