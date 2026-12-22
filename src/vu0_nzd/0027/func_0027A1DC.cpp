#include "common.h"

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
struct View {
    u8 pad[0x30];
    Vec eye, target, up;
    u8 pad60[0x24];
    f32 fov;
};
struct Playback {
    void *sound;
    s32 unk4;
    View *view;
    u8 padC[8];
    s32 length;
    bool fading, started;
#ifdef VERSION_SCPS_15096
    u8 pad1A[2];
    s32 vibrationFrame;
    u8 pad20[0x10];
#else
    u8 pad1A[0x16];
#endif
    u8 data[1];
};

extern "C" {
extern void *D_006981A8;
extern Playback *D_00649DB0;
extern void *D_0064943C;
extern const char D_006ED910[];
void *func_0015BDE0(void);
s32 *func_0015BA58(void *, s32);
void func_0015BE88(s32 *, s32, s32);
void func_0015BE30(s32 *, const char *, ...);
void func_002037C8(void);
View *func_0020BA94(void);
void func_0024CCBC(void *, f32);
void func_002540E4(void *, Vec, Vec, Vec, f32);
void func_00254094(void *, f32);
void func_00254280(void *);
void func_00265328(f32);
u8 func_002664FC(void *, f32);
void func_002666A0(f32);
s32 func_00266D14(f32);
s32 func_00266D88(void);
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
void func_00266D98(s32 *, s32 *, f32);
void func_0028FAF4(void *, s32, f32, f32);
#endif
f32 func_00266E58(void);
f32 func_00266E78(void);
s32 func_00266FC0(void);
void func_0026CDE0(f32);
void func_0026CCF0(f32);
void func_00289414(void *, f32);
f32 func_00367B80(void *, f32);
void func_0027A1DC(f32);
}

static inline Vec point(Vec v)
{
    Words tmp;
    /* matching device: insert W using the packed high pair. */
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(1.0f), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (Vec)__builtin_mips5900_pcpyld((Pair)tmp, (Pair)v);
}

void func_0027A1DC(f32)
{
    const f32 step = 1.0f / 59.94f;
    f32 volume = func_00367B80(D_006981A8, 1.0f);
    func_0024CCBC(D_00649DB0->sound, volume);
    s32 frame = func_00266D88();
    f32 time = frame * step;
    frame -= frame % func_00266D14(time);
    time = frame * step + 0.0001f;
    func_00265328(time);
    if (!D_00649DB0->fading) {
        f32 fade = func_00266E58();
        if (fade > 0.0f && time > D_00649DB0->length * step - fade) {
            if (func_00266FC0())
                func_0026CDE0(fade);
            else
                func_0026CCF0(fade);
            D_00649DB0->fading = true;
        }
    }
    if (!D_00649DB0->started) {
        f32 start = func_00266E78();
        if (start >= 0.0f && time > start) {
            func_002037C8();
            D_00649DB0->started = true;
        }
    }

    func_00289414(D_00649DB0->data, time);
    Sample sample;
    func_002664FC(&sample, time);
    View *view = D_00649DB0->view;
    Vec eye = point(sample.eye);
    f32 fov;
    /* matching device: sample the field of view once the eye vector is ready. */
    asm("lwc1 %0,%1" : "=f"(fov) : "m"(sample.fov), "r"(eye));
    view->eye = eye;
    /* matching device: store the field of view immediately after the eye. */
    asm("swc1 %1,%0" : "=m"(view->fov) : "f"(fov), "m"(view->eye));
    view->target = __builtin_mips5900_vadd(15, sample.eye, sample.direction, sample.eye);
    view->up = __builtin_mips5900_vmulf(15, sample.up, -1.0f, sample.up);
    view = func_0020BA94();
    Vec target = point(view->target);
    func_002540E4(D_0064943C, point(view->eye), target, view->up, 0.0f);
    func_00254094(D_0064943C, view->fov);
    func_00254280(D_0064943C);

    s32 *line = func_0015BA58(func_0015BDE0(), 2);
    func_0015BE88(line, 16, 16);
#ifdef VERSION_SCPS_15096
    if ((D_006354CC ^ 1) != 0) {
        s32 first, second;
        func_00266D98(&first, &second, time);
        if (D_00649DB0->vibrationFrame++ & 1)
            second = 0;
        func_0028FAF4(0, 5, first * 0.001867413753643632f, second * 0.003921568393707275f);
    }
#endif
    s32 minutes = (s32)(time * step);
    f32 remainder = time - minutes * 59.94f;
    s32 seconds = (s32)remainder;
    s32 hundredths = (s32)((remainder - seconds) * 100.0f);
    func_0015BE30(line, D_006ED910, minutes, seconds, hundredths,
                  frame / 2, frame / 2 % 30, frame & 1 ? '-' : 'X');
    func_002666A0(time);
}
