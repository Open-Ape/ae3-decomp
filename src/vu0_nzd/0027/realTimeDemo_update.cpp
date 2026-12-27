#include "demo_disc.h"
#include "demo_player.h"

/* matching device: -mvu0-use-vf1-vf31 enables the sampled vector operations.
 * -mno-check-zero-division omits the trap on the frame remainder. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Inferred from the sampled view vectors, frame clock and printed time. */
struct Sample {
    s32 unk0;
    f32 fov;
    Vec eye, direction, up;
};
struct DemoCamera {
    u8 pad[0x30];
    Vec eye, target, up;
    u8 pad60[0x24];
    f32 fov;
};

extern "C" {
extern void *D_006981A8;
extern void *D_0064943C;
extern const char D_006ED910[];
void *debugConsoles_get(void);
s32 *DebugConsoles_getConsole(void *, s32);
void Console_moveTo(s32 *, s32, s32);
void Console_print(s32 *, const char *, ...);
void music_start(void);
DemoCamera *cameras_getCurrent(void);
void DemoStream_setVolume(DemoStream *, f32);
void SceneCamera_lookAt(void *, Vec, Vec, Vec, f32);
void SceneCamera_setAngle(void *, f32);
void SceneCamera_update(void *);
void motStream_showTime(f32);
u8 motStream_getCamera(void *, f32);
void motStream_dropOldKeys(f32);
s32 motStream_getFrameStep(f32);
s32 motStream_getFrame(void);
#ifdef VERSION_SCPS_15096
void motStream_getVibration(s32 *, s32 *, f32);
void vibration_hold(void *, s32, f32, f32);
#endif
f32 motStream_getWhiteOutTime(void);
f32 motStream_getBgmStartTime(void);
s32 motStream_endsWhite(void);
void screenFade_toWhite(f32);
void screenFade_toBlack(f32);
void Subtitles_setTime(void *, f32);
f32 SoundConfig_scaleDemoStreamB(void *, f32);
void realTimeDemo_update(f32);
}

static inline Vec point(Vec v)
{
    Words tmp;
    /* matching device: insert W using the packed high pair. */
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(1.0f), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (Vec)__builtin_mips5900_pcpyld((Pair)tmp, (Pair)v);
}

/* Runs one frame of the demo: shows the actors at the current time, sets camera, subtitles and volume, starts the
 * stage music and the fade at the end. */
void realTimeDemo_update(f32)
{
    const f32 step = 1.0f / 59.94f;
    f32 volume = SoundConfig_scaleDemoStreamB(D_006981A8, 1.0f);
    DemoStream_setVolume(D_00649DB0->stream, volume);
    s32 frame = motStream_getFrame();
    f32 time = frame * step;
    frame -= frame % motStream_getFrameStep(time);
    time = frame * step + 0.0001f;
    motStream_showTime(time);
    if (!D_00649DB0->fading) {
        f32 fade = motStream_getWhiteOutTime();
        if (fade > 0.0f && time > D_00649DB0->length * step - fade) {
            if (motStream_endsWhite())
                screenFade_toWhite(fade);
            else
                screenFade_toBlack(fade);
            D_00649DB0->fading = true;
        }
    }
    if (!D_00649DB0->started) {
        f32 start = motStream_getBgmStartTime();
        if (start >= 0.0f && time > start) {
            music_start();
            D_00649DB0->started = true;
        }
    }

    Subtitles_setTime(D_00649DB0->subtitles, time);
    Sample sample;
    motStream_getCamera(&sample, time);
    DemoCamera *view = D_00649DB0->camera;
    Vec eye = point(sample.eye);
    f32 fov;
    /* matching device: sample the field of view once the eye vector is ready. */
    asm("lwc1 %0,%1" : "=f"(fov) : "m"(sample.fov), "r"(eye));
    view->eye = eye;
    /* matching device: store the field of view immediately after the eye. */
    asm("swc1 %1,%0" : "=m"(view->fov) : "f"(fov), "m"(view->eye));
    view->target = __builtin_mips5900_vadd(15, sample.eye, sample.direction, sample.eye);
    view->up = __builtin_mips5900_vmulf(15, sample.up, -1.0f, sample.up);
    view = cameras_getCurrent();
    Vec target = point(view->target);
    SceneCamera_lookAt(D_0064943C, point(view->eye), target, view->up, 0.0f);
    SceneCamera_setAngle(D_0064943C, view->fov);
    SceneCamera_update(D_0064943C);

    s32 *line = DebugConsoles_getConsole(debugConsoles_get(), 2);
    Console_moveTo(line, 16, 16);
#ifdef VERSION_SCPS_15096
    if (!isDemo()) {
        s32 first, second;
        motStream_getVibration(&first, &second, time);
        if (D_00649DB0->vibrationFrame++ & 1)
            second = 0;
        vibration_hold(0, 5, first * 0.001867413753643632f, second * 0.003921568393707275f);
    }
#endif
    s32 minutes = (s32)(time * step);
    f32 remainder = time - minutes * 59.94f;
    s32 seconds = (s32)remainder;
    s32 hundredths = (s32)((remainder - seconds) * 100.0f);
    Console_print(line, D_006ED910, minutes, seconds, hundredths,
                  frame / 2, frame / 2 % 30, frame & 1 ? '-' : 'X');
    motStream_dropOldKeys(time);
}
