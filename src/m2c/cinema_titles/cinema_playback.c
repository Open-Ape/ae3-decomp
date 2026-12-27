/* matching device: -fno-optimize-sibling-calls */
#include "common.h"
#include "m2c_ee_packed.h"
#include "cinema_clock.h"

extern void *D_006A5AA0, *D_006A5AA8;
extern void *D_006A5AA4;
extern void castKeeper_requestActor(void *, int, int, int);
extern void castKeeper_createActor(void *, int);
extern void castKeeper_setActorPosition(void *, int, s128);
extern void castKeeper_setActorDirection(void *, int, s128);
extern float castKeeper_playMotion(void *, int, int, float);
extern void castKeeper_afterCreateActor(void *, int);

typedef struct {
    int unused[2], current;
    struct {
        u8 pad[0x64];
        short ids[4];
        u8 tail[0x94];
    } *records;
} CastCatalog;
extern void cameraKeeper_select(void *, int);
extern void studioKeeper_restartSounds(void *);

/* Prepares the current film for playing: loads and places its actors and sets camera, clock and sounds back to the
 * start. */
void FilmList_beginPlayback(CastCatalog *catalog) {
    int i;
    cameraKeeper_select(D_006A5AA0, 0);
    for (i = 0; i < 4; i++) {
        int id = catalog->records[catalog->current].ids[i];
        if (id != -1) {
            s128 zero;
            castKeeper_requestActor(D_006A5AA4, i, id, 1);
            castKeeper_createActor(D_006A5AA4, i);
            zero = m2c_ee_ppacw_bits(0.0f, 0.0f);
            castKeeper_setActorPosition(D_006A5AA4, i, m2c_ee_ppacw(zero, zero));
            castKeeper_setActorDirection(D_006A5AA4, i, m2c_ee_ppacw(zero, m2c_ee_ppacw_bits(0.0f, 1.0f)));
            castKeeper_playMotion(D_006A5AA4, i, 1, 1.0f);
            castKeeper_afterCreateActor(D_006A5AA4, i);
        }
    }
#ifndef VERSION_SCPS_15096
    D_006A59F8->position = 0.0f;
#endif
    D_006A59F8->frame = 0;
    D_006A59F8->seconds = 0.016666666f;
    studioKeeper_restartSounds(D_006A5AA8);
}

extern int game_tvSystem;
extern void *D_006A5AB0;
extern void cameraKeeper_showTime(void *, float);
extern void cameraKeeper_showFrame(void *, int);
extern void castKeeper_showFrame(void *, int);
extern void captionKeeper_showFrame(void *, int);
extern void studioKeeper_playFrameSound(void *, int);

#ifdef VERSION_SCPS_15096
/* Shows one frame of the film and moves the clock on, probably by 1.2 frames on 50 Hz televisions; returns 1 once the
 * end is reached. */
int FilmList_stepPlayback(void) {
    int done = 0;
    int frame = D_006A59F8->frame;
    if (frame >= D_006A59F8->frames - 1) {
        frame = D_006A59F8->frames - 1;
        done = 1;
    }
    cameraKeeper_showFrame(D_006A5AA0, frame);
    castKeeper_showFrame(D_006A5AA4, frame);
    captionKeeper_showFrame(D_006A5AB0, frame);
    studioKeeper_playFrameSound(D_006A5AA8, frame);
    frame++;
    D_006A59F8->frame = frame;
    D_006A59F8->seconds = (frame + 1) * 0.016666666f;
    return done;
}
#else
/* Both paths advance the same scene. Mode 1 samples a fractional position
 * and uses its integer part for the cast and event tracks. */
int FilmList_stepPlayback(void) {
    int done = 0;
    if (game_tvSystem == 1) {
        float pos = D_006A59F8->position;
        int frame;
        if (pos >= D_006A59F8->frames - 1) {
            pos = D_006A59F8->frames - 1;
            done = 1;
        }
        frame = (int)pos;
        cameraKeeper_showTime(D_006A5AA0, pos);
        castKeeper_showFrame(D_006A5AA4, frame);
        captionKeeper_showFrame(D_006A5AB0, frame);
        studioKeeper_playFrameSound(D_006A5AA8, frame);
        pos += 1.19999993f;
        D_006A59F8->frame = (int)D_006A59F8->position;
        D_006A59F8->position = pos;
        D_006A59F8->seconds = (D_006A59F8->frame + 1) * 0.016666666f;
    } else {
        int frame = D_006A59F8->frame;
        if (frame >= D_006A59F8->frames - 1) {
            frame = D_006A59F8->frames - 1;
            done = 1;
        }
        cameraKeeper_showFrame(D_006A5AA0, frame);
        castKeeper_showFrame(D_006A5AA4, frame);
        captionKeeper_showFrame(D_006A5AB0, frame);
        studioKeeper_playFrameSound(D_006A5AA8, frame);
        frame++;
        D_006A59F8->frame = frame;
        D_006A59F8->seconds = (frame + 1) * 0.016666666f;
        D_006A59F8->position = frame;
    }
    return done;
}
#endif
