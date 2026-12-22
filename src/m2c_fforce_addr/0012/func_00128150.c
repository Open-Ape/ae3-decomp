/* matching device: -fforce-addr keeps the bases of the copied track fields in registers. */
#include "cinema_state.h"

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
typedef struct { u8 pad[0x64]; s16 cast[4]; u8 pad6C[4]; s8 mode; u8 pad71[0x15]; s8 id; } Scene;
typedef struct { u8 pad[0xC]; Scene *scene; } Studio;
typedef struct { u8 pad[0x14]; s32 first, last; } Resource;
typedef struct { void *data; } Cursor;

extern Actors *D_006A5AA4;
extern Camera *D_006A5AA0;
extern Voice *D_006A5AA8;
extern Studio *D_006A5AAC;
extern Caption **D_006A5AB0;
extern s32 D_0072F1E4;
extern char D_006C66B8[], D_006C66A8[];

/* matching device: the matched definition returns an untyped pointer. */
void *func_00252E1C(void);
/* matching device: the matched definition returns a s32. */
Scene *func_0012FB3C(Studio *);
s32 func_00252C18(void *);
s32 func_00252C70(void *, const char *, s32, s32, s32, s32);
/* matching device: the matched definition returns a s32. */
void func_00252CF0(void *, s32);
/* matching device: the matched definition returns an untyped pointer. */
Resource *func_00252D10(void *, s32);
void func_00252D28(void *, s32, s32, s32, s32);
/* matching device: the matched definition declares 1 argument. */
void func_00252CA4(void *, s32, s32);
/* matching device: the matched definition returns an untyped pointer. */
void *func_00498A38(s32);
void func_0038D0A8(void *, s32, f32, f32, f32, f32);
void *func_00252CD8(void *, s32, s32);
void func_0026E704(Cursor *, void *);
/* matching device: the matched definition returns a s32. */
Recording *func_0026E9C0(Cursor *, s32);
s32 sprintf(char *, const char *, ...);
void func_0026EA7C(Cursor *);
/* matching device: the matched definition declares 1 argument and it returns a s32. */
void func_00252C88(void *, s32);
void func_0013296C(CinemaState *, void (*)(void));
void func_00128F08(void);
void func_0026E7D8(Cursor *);

void func_001168A8(Actors *, s32);

void func_00128150(void)
{
    void *mgr = func_00252E1C();
    Scene *scene = func_0012FB3C(D_006A5AAC);
    if (start(cinema())) {
        Resource *res;
        D_0072F1E4 = func_00252C70(mgr, D_006C66B8, func_00252C18(func_00252E1C()), 64, -1, -1);
        func_00252CF0(mgr, 1);
        res = func_00252D10(mgr, D_0072F1E4);
        func_00252D28(mgr, D_0072F1E4, res->first, 1, res->last);
        func_00252CA4(mgr, D_0072F1E4, scene->id);
    }
    if (in_phase(cinema(), 3) && func_00252CD8(mgr, D_0072F1E4, scene->id)) {
        Cursor cursor;
        Recording *rec;
        s32 i, j;
        s16 *cast = scene->cast;

        func_0026E704(&cursor, func_00252CD8(mgr, D_0072F1E4, scene->id));
        rec = func_0026E9C0(&cursor, 0);
        s32 mode = scene->mode;
        D_006A5AAC->scene->mode = mode;
        for (i = 0; i < 4; ++i) {
            for (j = 0; j < 900; ++j) {
                /* matching device: pointer arithmetic keeps the slot offset as the first operand. */
                ActorFrame *dst = *(D_006A5AA4->track + i) + j;
                dst->pos[0] = rec->actors[i][j].pos[0];
                dst->pos[1] = rec->actors[i][j].pos[1];
                dst->dir[0] = rec->actors[i][j].dir[0];
                dst->dir[1] = rec->actors[i][j].dir[1];
                dst->flags = rec->actors[i][j].flags;
                dst->value = rec->actors[i][j].value;
            }
            if (*cast == -1)
                func_001168A8(D_006A5AA4, i);
            ++cast;
        }
        /* matching device: retain the one-iteration camera track loop. */
        for (i = 0; i < 1; ++i) {
            for (j = 0; j < 900; ++j) {
                CameraFrame *dst = *(D_006A5AA0->track + i) + j;
                dst->pos[0] = rec->camera[j].pos[0];
                dst->pos[1] = rec->camera[j].pos[1];
                dst->dir[0] = rec->camera[j].dir[0];
                dst->dir[1] = rec->camera[j].dir[1];
                dst->dir[2] = rec->camera[j].dir[2];
                dst->zoom = rec->camera[j].zoom;
            }
        }
        for (i = 0; i < 15; ++i) {
            Caption *dst = &(*D_006A5AB0)[i];
            dst->start = rec->captions[i].start;
            dst->end = rec->captions[i].end;
            sprintf(dst->text, D_006C66A8, rec->captions[i].text);
        }
        for (i = 0; i < 900; ++i)
            D_006A5AA8->cues[i] = rec->cues[i];

        func_0026EA7C(&cursor);
        func_00252C88(mgr, D_0072F1E4);
        func_0013296C(cinema(), func_00128F08);
        func_0026E7D8(&cursor);
    }
    if (in_phase(cinema(), 2))
        func_0038D0A8(func_00498A38(0), 0, 0, 0, 0, 1.0f);
}
