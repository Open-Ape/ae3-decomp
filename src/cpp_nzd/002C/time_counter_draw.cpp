#include "common.h"

struct Track {
    s32 id;
    s32 length;
    s32 frame;
    s32 unkC;
};

struct TimeTracks {
    Track digits[4];
    Track loop;      /* 40 */
    Track panel;     /* 50 */
    Track mark;      /* 60 */
    Track fadeTrack; /* 70 */
    Track fadeLabel; /* 80 */
    s32 fade;        /* 90 */
};

struct Digits {
    f32 tens, ones, tenths, hundredths;
};

extern "C" {
s32 func_002EB150();
f32 func_002EB1A8();
void func_0038D9CC(void *ui, s32 flags);
void func_0038F028(void *ui, s32 index, f32 time);
void func_0038F440(void *ui, s32 index, f32 time);
void func_0038F5D4(void *ui, s32 index, f32 time);
}

static inline void setMark(void *ui, TimeTracks *tracks, f32 color)
{
    func_0038F028(ui, tracks->mark.id, color);
    func_0038F028(ui, tracks->panel.id, color);
}

extern "C" void func_002C2184(void *ui, TimeTracks *tracks)
{
    s32 state = func_002EB150();
    if (state == 0) {
        if (tracks->fade >= 0) {
            func_0038F028(ui, tracks->fadeTrack.id, tracks->fade);
            func_0038F028(ui, tracks->fadeLabel.id, tracks->fade);
            func_0038D9CC(ui, 8);
            tracks->fade--;
        }
        return;
    }
    f32 time = func_002EB1A8();
    if (state == 1)
        time = 10.0f;
    f32 fraction = time - (s32)time;
    if (++tracks->fade > 10)
        tracks->fade = 10;
    func_0038F028(ui, tracks->fadeTrack.id, tracks->fade);
    func_0038F028(ui, tracks->fadeLabel.id, tracks->fade);
    switch (func_002EB150()) {
    case 1:
    case 2:
        setMark(ui, tracks, 0.0f);
        break;
    case 3:
        if (time > 10.0f) {
            time -= 10.0f;
            setMark(ui, tracks, 1.0f);
        } else {
            setMark(ui, tracks, 2.0f);
        }
        break;
    }
    func_0038F028(ui, tracks->loop.id, tracks->loop.frame);
    if (++tracks->loop.frame >= tracks->loop.length)
        tracks->loop.frame = 0;
    func_0038F440(ui, tracks->panel.id, tracks->panel.frame);
    if (++tracks->panel.frame >= tracks->panel.length)
        tracks->panel.frame = 0;

    Digits d;
    d.ones = (s32)time % 10;
    d.tens = (s32)(time * 0.1f) % 10;
    d.tenths = (s32)(time * 10.0f) % 10;
    d.hundredths = (s32)(time * 100.0f) % 10;
    if (fraction > 0.9f) {
        f32 roll = 1.0f - (1.0f - fraction) * 9.999997f;
        d.ones += roll;
        if (d.ones > 9.0f)
            d.tens += roll;
    }
    func_0038F5D4(ui, tracks->digits[0].id, d.ones);
    func_0038F5D4(ui, tracks->digits[1].id, d.tens);
    func_0038F028(ui, tracks->digits[2].id, (s32)d.hundredths);
    func_0038F028(ui, tracks->digits[3].id, (s32)d.tenths);
    func_0038D9CC(ui, 8);
}
