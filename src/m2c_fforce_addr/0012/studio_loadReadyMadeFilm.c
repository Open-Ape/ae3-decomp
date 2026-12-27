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
void *fileReader(void);
/* matching device: the matched definition returns a s32. */
Scene *FilmList_getCurrentFilm(Studio *);
s32 FileReader_getDefaultAllocator(void *);
s32 FileReader_openChunkFile(void *, const char *, s32, s32, s32, s32);
/* matching device: the matched definition returns a s32. */
void FileReader_updateChunkFiles(void *, s32);
/* matching device: the matched definition returns an untyped pointer. */
Resource *FileReader_getChunkFileHead(void *, s32);
void FileReader_setChunkSize(void *, s32, s32, s32, s32);
/* matching device: the matched definition declares 1 argument. */
void FileReader_requestChunk(void *, s32, s32);
/* matching device: the matched definition returns an untyped pointer. */
void *filmEffect_getInstance(s32);
void FilmEffect_drawColor(void *, s32, f32, f32, f32, f32);
void *FileReader_getChunk(void *, s32, s32);
void ArchiveReader_construct(Cursor *, void *);
/* matching device: the matched definition returns a s32. */
Recording *ArchiveReader_getBinaryData(Cursor *, s32);
s32 sprintf(char *, const char *, ...);
void ArchiveReader_removeResources(Cursor *);
/* matching device: the matched definition declares 1 argument and it returns a s32. */
void FileReader_closeChunkFile(void *, s32);
void CinemaState_setNext(CinemaState *, void (*)(void));
void studio_leaveFilmList(void);
void ArchiveReader_destruct(Cursor *);

void castKeeper_clearTrack(Actors *, s32);

/* Loads a ready-made film from the disc for editing: 900 steps for four actors and the camera, 15 captions and the
 * sounds. */
void studio_loadReadyMadeFilm(void)
{
    void *mgr = fileReader();
    Scene *scene = FilmList_getCurrentFilm(D_006A5AAC);
    if (start(cinema())) {
        Resource *res;
        D_0072F1E4 = FileReader_openChunkFile(mgr, D_006C66B8, FileReader_getDefaultAllocator(fileReader()), 64, -1, -1);
        FileReader_updateChunkFiles(mgr, 1);
        res = FileReader_getChunkFileHead(mgr, D_0072F1E4);
        FileReader_setChunkSize(mgr, D_0072F1E4, res->first, 1, res->last);
        FileReader_requestChunk(mgr, D_0072F1E4, scene->id);
    }
    if (in_phase(cinema(), 3) && FileReader_getChunk(mgr, D_0072F1E4, scene->id)) {
        Cursor cursor;
        Recording *rec;
        s32 i, j;
        s16 *cast = scene->cast;

        ArchiveReader_construct(&cursor, FileReader_getChunk(mgr, D_0072F1E4, scene->id));
        rec = ArchiveReader_getBinaryData(&cursor, 0);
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
                castKeeper_clearTrack(D_006A5AA4, i);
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

        ArchiveReader_removeResources(&cursor);
        FileReader_closeChunkFile(mgr, D_0072F1E4);
        CinemaState_setNext(cinema(), studio_leaveFilmList);
        ArchiveReader_destruct(&cursor);
    }
    if (in_phase(cinema(), 2))
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0, 0, 0, 1.0f);
}
