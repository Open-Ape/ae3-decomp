/* matching device: -fforce-addr keeps the bases of the copied track fields in registers. */
#include "cinema_state.h"
#include <stdio.h>

/* Track names and fields inferred from the frame counts, copy strides and callback setup. */
typedef struct { f32 pos[2]; f32 dir[2]; f32 value; u16 flags; } ActorFrame;
typedef struct { f32 pos[2]; f32 dir[3]; f32 zoom; } CameraFrame;
typedef struct { u16 start, end; char text[64]; } Caption;
typedef struct {
    ActorFrame actors[4][900];
    CameraFrame camera[900];
    Caption captions[15];
    u8 cues[900];
} Recording;
typedef struct { u8 pad[0x64]; ActorFrame *track[4]; } Actors;
typedef struct { u8 pad[0x44]; CameraFrame *track[1]; } Camera;
typedef struct { u8 pad[0xC]; u8 *cues; } Voice;
/* Layout inferred from the reads and writes of the time file. */
typedef struct {
    u8 pad[0x10];
    u8 complete;
    u8 gap[0xF];
    s32 result, reserved, count, unknown[2], mode;
} SaveRequest;

extern Actors *D_006A5AA4;
extern Camera *D_006A5AA0;
extern Voice *D_006A5AA8;
extern Caption **D_006A5AB0;
extern s8 D_0072C798;
extern char D_00771530[];
extern char D_006C5860[], D_006C5870[], D_006C5880[];
void MemoryCard_construct(void *);
void MemoryCard_update(void *);
/* matching device: the matched definition returns an untyped pointer. */
char *filmSave_getProductCode(void);
/* matching device: the matched definition declares a word first and an untyped pointer second. */
void MemoryCard_setFolder(void *, char *);
/* matching device: the matched definition returns a s32. */
void *MemoryManager_allocate(s32, char *, char *);
void MemoryManager_free(void *);
/* matching device: the matched definition returns an untyped pointer. */
void *filmEffect_getInstance(s32);
void FilmEffect_drawColor(void *, s32, f32, f32, f32, f32);
/* matching device: the matched definition declares a char pointer and a word. */
void CinemaState_setNext(CinemaState *, void (*)(void));

static inline SaveRequest *request(void)
{
    if (!D_0072C798) {
        MemoryCard_construct(D_00771530);
        D_0072C798 = 1;
    }
    return (SaveRequest *)D_00771530;
}

extern char D_006C5498[], D_006C5838[];
extern Recording *D_0072E7A0;
extern u8 D_0072E7A4;
extern void *D_006A5AAC;
/* matching device: the matched definition returns a s32. */
s8 *FilmList_getCurrentFilm(void *);
/* matching device: the matched definition declares its last three arguments as words. */
s32 MemoryCard_read(void *, char *, void *, s32);
void filmSave_showLoaded(void);
void filmSave_showLoadFailed(void);

/* Loads the saved recording and copies its tracks to the live actors, camera, captions and cues. */
void filmSave_loadRecording(void)
{
    char path[256];
    s32 i, j;
    if (start(cinema())) {
        s32 slot;
        D_0072E7A0 = MemoryManager_allocate(sizeof(Recording), D_006C5860, D_006C5838);
        slot = FilmList_getCurrentFilm(D_006A5AAC)[0x7A];
#ifdef VERSION_SCPS_15096
        sprintf(path, D_006C5498, slot + 10);
#else
        sprintf(path, D_006C5498, filmSave_getProductCode(), slot + 10);
#endif
        MemoryCard_setFolder(request(), path);
        MemoryCard_read(request(), D_006C5870, D_0072E7A0, sizeof(Recording));
        D_0072E7A4 = 0;
    }
    if (in_phase(cinema(), 0)) {
        MemoryCard_update(request());
        if (request()->mode != 2 || request()->count)
            D_0072E7A4 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (!D_0072E7A4) {
            if (request()->result >= 0) {
                for (i = 0; i < 4; ++i) {
                    for (j = 0; j < 900; ++j) {
                        /* matching device: pointer arithmetic keeps the slot offset as the first operand. */
                        ActorFrame *dst = *(D_006A5AA4->track + i) + j;
                        dst->pos[0] = D_0072E7A0->actors[i][j].pos[0];
                        dst->pos[1] = D_0072E7A0->actors[i][j].pos[1];
                        dst->dir[0] = D_0072E7A0->actors[i][j].dir[0];
                        dst->dir[1] = D_0072E7A0->actors[i][j].dir[1];
                        dst->flags = D_0072E7A0->actors[i][j].flags;
                        dst->value = D_0072E7A0->actors[i][j].value;
                    }
                }
                /* matching device: retain the one-iteration camera track loop. */
                for (i = 0; i < 1; ++i) {
                    for (j = 0; j < 900; ++j) {
                        CameraFrame *dst = *(D_006A5AA0->track + i) + j;
                        dst->pos[0] = D_0072E7A0->camera[j].pos[0];
                        dst->pos[1] = D_0072E7A0->camera[j].pos[1];
                        dst->dir[0] = D_0072E7A0->camera[j].dir[0];
                        dst->dir[1] = D_0072E7A0->camera[j].dir[1];
                        dst->dir[2] = D_0072E7A0->camera[j].dir[2];
                        dst->zoom = D_0072E7A0->camera[j].zoom;
                    }
                }
                for (i = 0; i < 15; ++i) {
                    Caption *dst = &(*D_006A5AB0)[i];
                    dst->start = D_0072E7A0->captions[i].start;
                    dst->end = D_0072E7A0->captions[i].end;
                    sprintf(dst->text, D_006C5880, D_0072E7A0->captions[i].text);
                }
                for (i = 0; i < 900; ++i)
                    D_006A5AA8->cues[i] = D_0072E7A0->cues[i];
                CinemaState_setNext(cinema(), filmSave_showLoaded);
            } else {
                CinemaState_setNext(cinema(), filmSave_showLoadFailed);
            }
        } else {
            CinemaState_setNext(cinema(), filmSave_showLoadFailed);
        }
        MemoryManager_free(D_0072E7A0);
    }
}
