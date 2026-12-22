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
void func_002565D8(void *);
void func_00256640(void *);
/* matching device: the matched definition returns an untyped pointer. */
char *func_00118F2C(void);
/* matching device: the matched definition declares a word first and an untyped pointer second. */
void func_002569E0(void *, char *);
/* matching device: the matched definition returns a s32. */
void *func_0036EDAC(s32, char *, char *);
void func_0036EDE8(void *);
/* matching device: the matched definition returns an untyped pointer. */
void *func_00498A38(s32);
void func_0038D0A8(void *, s32, f32, f32, f32, f32);
/* matching device: the matched definition declares a char pointer and a word. */
void func_0013296C(CinemaState *, void (*)(void));

static inline SaveRequest *request(void)
{
    if (!D_0072C798) {
        func_002565D8(D_00771530);
        D_0072C798 = 1;
    }
    return (SaveRequest *)D_00771530;
}

typedef struct { u8 pad[0x18]; s32 slot; } Selection;
extern char D_006C5C38[], D_006C5C90[];
extern Recording *D_0072ECB0;
extern u8 D_0072ECB4;
/* matching device: the matched definition returns an untyped pointer. */
Selection *func_00498AB8(s32);
/* matching device: the matched definition declares its last three arguments as words. */
s32 func_00256AD8(void *, char *, void *, s32);
void func_0012250C(void);
void func_0012063C(void);

/* Copies the live tracks into one recording buffer and saves it. */
void func_00121F7C(void)
{
    char path[256];
    s32 i, j;
    if (start(cinema())) {
        s32 slot = func_00498AB8(0)->slot + 10;
#ifdef VERSION_SCPS_15096
        sprintf(path, D_006C5C38, slot);
#else
        sprintf(path, D_006C5C38, func_00118F2C(), slot);
#endif
        func_002569E0(request(), path);
        D_0072ECB0 = func_0036EDAC(sizeof(Recording), D_006C5860, D_006C5C90);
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
        func_00256AD8(request(), D_006C5870, D_0072ECB0, sizeof(Recording));
    }
    if (in_phase(cinema(), 0)) {
        func_00256640(request());
        if (request()->mode != 2 || request()->count)
            D_0072ECB4 = 1;
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3) && request()->complete) {
        if (!D_0072ECB4) {
            if (request()->result >= 0)
                func_0013296C(cinema(), func_0012250C);
            else
                func_0013296C(cinema(), func_0012063C);
        } else {
            func_0013296C(cinema(), func_0012063C);
        }
        func_0036EDE8(D_0072ECB0);
    }
}
