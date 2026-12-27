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

typedef struct { u8 pad[0x18]; s32 slot; } Selection;
extern char D_006C5C38[], D_006C5C90[];
extern Recording *D_0072ECB0;
extern u8 D_0072ECB4;
/* matching device: the matched definition returns an untyped pointer. */
Selection *filmSave_getInstance(s32);
/* matching device: the matched definition declares its last three arguments as words. */
s32 MemoryCard_write(void *, char *, void *, s32);
void filmSave_writeIconInfo(void);
void filmSave_showSaveFailed(void);

/* Copies the live tracks into one recording buffer and saves it. */
void filmSave_writeRecording(void)
{
    char path[256];
    s32 i, j;
    if (start(cinema())) {
        s32 slot = filmSave_getInstance(0)->slot + 10;
#ifdef VERSION_SCPS_15096
        sprintf(path, D_006C5C38, slot);
#else
        sprintf(path, D_006C5C38, filmSave_getProductCode(), slot);
#endif
        MemoryCard_setFolder(request(), path);
        D_0072ECB0 = MemoryManager_allocate(sizeof(Recording), D_006C5860, D_006C5C90);
        for (i = 0; i < 4; ++i) {
            for (j = 0; j < 900; ++j) {
                /* matching device: pointer arithmetic keeps the slot offset as the first operand. */
                ActorFrame *src = *(D_006A5AA4->track + i) + j;
                D_0072ECB0->actors[i][j].pos[0] = src->pos[0];
                D_0072ECB0->actors[i][j].pos[1] = src->pos[1];
                D_0072ECB0->actors[i][j].dir[0] = src->dir[0];
                D_0072ECB0->actors[i][j].dir[1] = src->dir[1];
                D_0072ECB0->actors[i][j].flags = src->flags;
                D_0072ECB0->actors[i][j].value = src->value;
            }
        }
        /* matching device: retain the one-iteration camera track loop. */
        for (i = 0; i < 1; ++i) {
            for (j = 0; j < 900; ++j) {
                CameraFrame *src = *(D_006A5AA0->track + i) + j;
                D_0072ECB0->camera[j].pos[0] = src->pos[0];
                D_0072ECB0->camera[j].pos[1] = src->pos[1];
                D_0072ECB0->camera[j].dir[0] = src->dir[0];
                D_0072ECB0->camera[j].dir[1] = src->dir[1];
                D_0072ECB0->camera[j].dir[2] = src->dir[2];
                D_0072ECB0->camera[j].zoom = src->zoom;
            }
        }
        for (i = 0; i < 15; ++i) {
            Caption *src = &(*D_006A5AB0)[i];
            D_0072ECB0->captions[i].start = src->start;
            D_0072ECB0->captions[i].end = src->end;
            sprintf(D_0072ECB0->captions[i].text, D_006C5880, src->text);
        }
        for (i = 0; i < 900; ++i)
            D_0072ECB0->cues[i] = D_006A5AA8->cues[i];
        D_0072ECB4 = 0;
        MemoryCard_write(request(), D_006C5870, D_0072ECB0, sizeof(Recording));
    }
    if (in_phase(cinema(), 0)) {
        MemoryCard_update(request());
        if (request()->mode != 2 || request()->count)
            D_0072ECB4 = 1;
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (!D_0072ECB4) {
            if (request()->result >= 0)
                CinemaState_setNext(cinema(), filmSave_writeIconInfo);
            else
                CinemaState_setNext(cinema(), filmSave_showSaveFailed);
        } else {
            CinemaState_setNext(cinema(), filmSave_showSaveFailed);
        }
        MemoryManager_free(D_0072ECB0);
    }
}
