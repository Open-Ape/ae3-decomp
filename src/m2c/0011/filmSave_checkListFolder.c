#include "cinema_state.h"
#include <stdio.h>
#include <string.h>

/* Partial layout from the memory card worker. */
typedef struct CardJob {
    u8 pad[0x10];
    u8 done;
    u8 gap[0xF];
    int lastResult, infoResult, lastInfoResult, infoCount, type, lastType;
} CardJob;

/* One result of the directory scan. */
typedef struct {
    u8 created[8], modified[8];
    int size;
    u8 pad[12];
    char name[32];
} FileEntry;

/* The two texts of a slot record, which start four bytes into the record. */
typedef struct {
    char title[0x40];
    char place[0x20];
    s16 numbers[4];
    u8 pad68[3];
    u8 status;
    u8 pad6C[10];
    s8 index;
} RecordText;

/* Field names are inferred from the directory and record checks. */
typedef struct {
    int head;
    RecordText text;
    u8 tail[0x100 - sizeof(int) - sizeof(RecordText)];
} Record;

extern s8 D_0072C798;
extern CardJob D_00771530;
extern int D_0072DF84, D_0072DF88;
extern FileEntry D_0072E3C0[10];
extern char D_0072E648[];
extern u8 D_0072E640;
extern u8 D_0072E298;
extern Record D_0072E2A8;
/* matching device: name the text at +4 separately to preserve the scan's store order. */
extern RecordText D_0072E2AC;
extern char *D_006A5AAC;
extern char D_006C5498[], D_006C54A0[], D_006C54A8[], D_006C5718[];

extern void MemoryCard_construct(void *);
extern void MemoryCard_update(CardJob *);
/* matching device: use the returned word pointer as a string for sprintf. */
extern char *filmSave_getProductCode(void);
/* matching device: the first word holds the job address and the second points to the path. */
extern void MemoryCard_setFolder(CardJob *, char *);
/* matching device: type the pattern and the final address word as pointers. */
extern s32 MemoryCard_list(void *, const char *, int, int, FileEntry *);
extern void FilmList_setFilm(void *, int, s32);
extern void FilmList_setCount(char *, int);
extern s32 **filmEffect_getInstance(int);
extern void FilmEffect_drawColor(void *, int, float, float, float, float);
/* matching device: expose the state pointer and the callback stored as a word at offset 12. */
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void filmSave_showListInterrupted(void);
extern void filmSave_showListReadFailed(void);
extern void filmSave_readListRecord(void);
extern void filmSave_waitBeforeNextFolder(void);
extern void filmSave_showLoaded(void);

/* matching device: repeat the initialization guard at each request access. */
static inline void ensure_request(void) {
    if (!D_0072C798) {
        MemoryCard_construct(&D_00771530);
        D_0072C798 = 1;
    }
}

/* matching device: take the request address after checking initialization. */
static inline CardJob *request(void) {
    ensure_request();
    return &D_00771530;
}

/* matching device: the scan and the missing-file path fill the same
 * placeholder in different store orders. */
static inline void store_wrong_size(void) {
    void *owner;
    sprintf(D_0072E2AC.title, D_006C5718);
    sprintf(D_0072E2AC.place, D_006C5718);
    D_0072E2AC.numbers[0] = -1;
    D_0072E2AC.status = 4;
    D_0072E2AC.numbers[1] = -1;
    D_0072E2AC.numbers[2] = -1;
    D_0072E2AC.index = D_0072DF84;
    owner = D_006A5AAC;
    D_0072E2AC.numbers[3] = -1;
    FilmList_setFilm(owner, D_0072DF88, (s32)&D_0072E2AC - offsetof(Record, text));
}

static inline void store_missing(void) {
    RecordText *text = &D_0072E2A8.text;
    /* matching device: keep the format in s0 and the record text in s1 across both calls. */
    register char *blank asm("s0") = D_006C5718;
    sprintf(text->title, blank);
    sprintf(text->place, blank);
    text->numbers[0] = -1;
    text->numbers[1] = -1;
    text->index = D_0072DF84;
    text->status = 4;
    text->numbers[2] = -1;
    text->numbers[3] = -1;
    FilmList_setFilm(D_006A5AAC, D_0072DF88, (s32)&D_0072E2A8);
}

/* matching device: the skipped-file path uses the saved address of the
 * singleton pointer for both the null test and the reload. */
static inline CinemaState *from_slot(CinemaState **slot) {
    if (!*slot) {
        CinemaState *state = _Znwj(sizeof(CinemaState));
        CinemaState_construct(state);
        *slot = state;
    }
    return *slot;
}

static inline void next_file(CinemaState **slot) {
    if (D_0072DF84 >= 20) {
        CinemaState_setNext(from_slot(slot), filmSave_showLoaded);
        FilmList_setCount(D_006A5AAC, D_0072DF88);
    } else {
        CinemaState_setNext(from_slot(slot), filmSave_waitBeforeNextFolder);
    }
}

/* Looks into one film folder of the memory card: a complete film is read next, an incomplete one gets a line marked as
 * broken, an empty place is skipped. */
void filmSave_checkListFolder(void) {
    char path[256];
    if (start(cinema())) {
#ifdef VERSION_SCPS_15096
        sprintf(path, D_006C5498, D_0072DF84 + 10);
#else
        sprintf(path, D_006C5498, filmSave_getProductCode(), D_0072DF84 + 10);
#endif
        MemoryCard_setFolder(request(), path);
#ifdef VERSION_SCPS_15096
        sprintf(D_0072E648, D_006C54A0, D_0072DF84 + 10);
#else
        sprintf(D_0072E648, D_006C54A0, filmSave_getProductCode(), D_0072DF84 + 10);
#endif
        MemoryCard_list(request(), D_006C54A8, 0, 10, D_0072E3C0);
        D_0072E640 = 0;
    }
    if (in_phase(cinema(), 0)) {
        MemoryCard_update(request());
        if (request()->lastType != 2 || request()->lastInfoResult)
            D_0072E640 = 1;
    }

    /* matching device: form this address at the phase 2 check. */
    CinemaState **slot = &D_006A5A98;
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->done) {
        if (D_0072E640) {
            if (D_0072E298)
                CinemaState_setNext(cinema(), filmSave_showListReadFailed);
            else
                CinemaState_setNext(cinema(), filmSave_showListInterrupted);
        } else if (request()->lastResult == 6) {
            u8 found;
            {
                /* matching device: stage the initial flag in t7 before the scan. */
                register int none asm("t7") = 0;
                found = none;
            }
            int i;
            for (i = 0; i < request()->lastResult; i++) {
                /* matching device: evaluate the size test even if the name differs. */
                if ((strcmp(D_0072E648, D_0072E3C0[i].name) == 0) & (D_0072E3C0[i].size != 0x100)) {
                    store_wrong_size();
                    D_0072DF88++;
                    D_0072DF84++;
                    found = 1;
                }
            }
            if (found) {
                if (D_0072DF84 >= 20) {
                    CinemaState_setNext(cinema(), filmSave_showLoaded);
                    FilmList_setCount(D_006A5AAC, D_0072DF88);
                } else {
                /* matching device: share this callback lookup with the missing-file path. */
                again:
                    CinemaState_setNext(cinema(), filmSave_waitBeforeNextFolder);
                }
            } else {
                CinemaState_setNext(cinema(), filmSave_readListRecord);
            }
#ifdef VERSION_SCPS_15096
        } else if (request()->lastResult >= 0) {
#else
        /* matching device: bitwise OR preserves both guarded result reads. */
        } else if ((request()->lastResult >= 0) | (request()->lastResult == -6)) {
#endif
        missing:
            store_missing();
            D_0072DF84++;
            D_0072DF88++;
            if (D_0072DF84 < 20)
                goto again;
            CinemaState_setNext(cinema(), filmSave_showLoaded);
            FilmList_setCount(D_006A5AAC, D_0072DF88);
        } else {
            D_0072DF84++;
            next_file(slot);
            /* matching device: give missing a second predecessor until the
             * first CSE pass. The test folds away, preserving the s3 reload. */
            int retry = 0;
            if (retry == 1)
                goto missing;
        }
    }
}
