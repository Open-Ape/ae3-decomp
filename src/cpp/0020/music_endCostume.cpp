// music_endCostume: ends the current music transition and either restarts the main track or marks it as settled.
#include "common.h"

struct WeightSource;

struct Music {
    s32 mode;
    u32 state;
    u8 unk8[0x28];
    s32 handle;      /* 0x30 */
    u8 playing;      /* 0x34 */
    u8 unk35[3];
    s32 result;      /* 0x38 */
    u8 notified;     /* 0x3C */
    u8 unk3D[3];
    s32 transition;  /* 0x40 */
    s32 unk44;
    s32 volumeId;    /* 0x48 */
};

extern "C" {
extern u8 preference_disable_bgm;
extern Music *D_006477E8;
extern WeightSource *D_006981A8;
extern void **D_006981D0;

void music_fadeTo(f32 volume, f32 time);
s32 SoundStream_setVolume(u32 id, s32 percent);
void bgm_play(s32 handle);
void bgm_resume(s32 handle);
void costumeBgm_stop();
f32 SoundConfig_getMusicVolume(WeightSource *source, f32 factor);
s32 genieSongs_stopSelected();
void SpuCache_requestExchange(void **);
}

static inline void setState(u32 state)
{
    D_006477E8->state = state;
}

static inline void stopTransition(Music *music)
{
    bgm_resume(music->transition);
    genieSongs_stopSelected();
    music->transition = 0;
}

static inline void restoreVolume(Music *music)
{
    if (music->volumeId >= 0) {
        SoundStream_setVolume(music->volumeId, (s32)(SoundConfig_getMusicVolume(D_006981A8, 1.0f) * 100.0f));
    }
}

static inline void clearResult()
{
    Music *music = D_006477E8;

    costumeBgm_stop();
    music->result = 0;
    if (music->notified) {
        SpuCache_requestExchange(D_006981D0);
        music->notified = 0;
    }
}

static inline void resume()
{
    Music *music = D_006477E8;

    if (music->state == 3) {
        music_fadeTo(1.0f, 0.33f);
    } else if (music->playing) {
        bgm_resume(music->handle);
        music_fadeTo(0.0f, 0.0f);
        music_fadeTo(1.0f, 1.0f);
    } else {
        bgm_play(music->handle);
        music->playing = 1;
    }
}

static inline void settle()
{
    Music *music = D_006477E8;

    if (music->state - 5 < 3) { /* states 5, 6 and 7 */
        music->state = 8;
    } else {
        music->state = 1;
    }
}

/* Ends the song of the costume and the dance and restores the song of the area to full volume when the hero loses his
 * costume or breaks off the transformation. */
extern "C" void music_endCostume()
{
    if (preference_disable_bgm) {
        return;
    }

    Music *music = D_006477E8;
    if (music->state < 3 || music->state == 8) {
        return;
    }

    if (music->mode == 1) {
        music_fadeTo(1.0f, 0.33f);
        setState(1);
    } else if (music->mode == 2) {
        stopTransition(music);
        music = D_006477E8;
        restoreVolume(music);
        setState(1);
    } else {
        stopTransition(music);
        clearResult();
        resume();
        settle();
    }
}
