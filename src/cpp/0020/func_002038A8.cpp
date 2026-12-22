// func_002038A8: ends the current music transition and either restarts the main track or marks it as settled.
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
extern u8 D_006354FB;
extern Music *D_006477E8;
extern WeightSource *D_006981A8;
extern void **D_006981D0;

void func_00202DE8(f32 volume, f32 time);
s32 func_0035E678(u32 id, s32 percent);
void func_00362C94(s32 handle);
void func_00362D64(s32 handle);
void func_0036398C();
f32 func_003679A4(WeightSource *source, f32 factor);
s32 func_00368388();
void func_003695E4(void **);
}

static inline void setState(u32 state)
{
    D_006477E8->state = state;
}

static inline void stopTransition(Music *music)
{
    func_00362D64(music->transition);
    func_00368388();
    music->transition = 0;
}

static inline void restoreVolume(Music *music)
{
    if (music->volumeId >= 0) {
        func_0035E678(music->volumeId, (s32)(func_003679A4(D_006981A8, 1.0f) * 100.0f));
    }
}

static inline void clearResult()
{
    Music *music = D_006477E8;

    func_0036398C();
    music->result = 0;
    if (music->notified) {
        func_003695E4(D_006981D0);
        music->notified = 0;
    }
}

static inline void resume()
{
    Music *music = D_006477E8;

    if (music->state == 3) {
        func_00202DE8(1.0f, 0.33f);
    } else if (music->playing) {
        func_00362D64(music->handle);
        func_00202DE8(0.0f, 0.0f);
        func_00202DE8(1.0f, 1.0f);
    } else {
        func_00362C94(music->handle);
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

extern "C" void func_002038A8()
{
    if (D_006354FB) {
        return;
    }

    Music *music = D_006477E8;
    if (music->state < 3 || music->state == 8) {
        return;
    }

    if (music->mode == 1) {
        func_00202DE8(1.0f, 0.33f);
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
