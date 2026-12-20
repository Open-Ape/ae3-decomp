#include "common.h"

/* The two frame limits and the playback position are inferred from the time checks. */
typedef struct { u8 pad[0x24]; f32 position; } Track;
typedef struct {
    u8 pad[0x124];
    Track *track;
    u8 gap[0x28];
    f32 start, end;
} Playback;

typedef struct {
    u8 pad[0x58];
    s32 current, previous, step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8], disabled, gap79[0x67];
    void *first;
    u8 gapE4[0x40];
    void *second;
    u8 gap128[0xC];
    Playback *playback;
    u8 gap138[0x28];
    u8 *audio;
    u8 gap164[0x2CCC];
    u8 done[3], pad2E33;
    f32 value[3];
} Object;

void func_001043E8(Object *, s32, u8);
void func_00104470(Object *, s32);
f32 func_001044B8(Object *, s32);
s32 func_001057F4(void);
f32 func_0010B0D4(s32, s32);
void func_0010B2AC(void *, s32);
void func_0010E974(void *);
void func_0010EFE0(u8 *, const char *);
f32 func_0010F7A8(void *, s32, f32);
f32 func_002773D4(void *, s32, s32);

extern char D_006BB688[], D_006BB690[];
extern char D_006BC4F0[], D_006BC508[], D_006BC520[], D_006BC538[], D_006BC550[], D_006BC568[];
extern u8 D_0072C6E4;
extern s32 D_0072DDA8;

void func_0045DA6C(Object *p)
{
    s32 step = -1;
    f32 start = func_0010B0D4(0, 0) * 0.03333333f;
    f32 end = func_0010B0D4(0, 1) * 0.03333333f;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;

    switch (step) {
    case 0: {
        f32 first = func_0010B0D4(0, 0) * 0.03333333f;
        f32 last = func_0010B0D4(0, 1);
        Playback *playback = p->playback;
        playback->start = first;
        playback->end = (last - 1.0f) * 0.03333333f;
        if (p->current - 1 != p->previous) {
            func_0010EFE0(p->first, D_006BB690);
            func_0010E974(p->first);
            func_0010F7A8(p->first, 0, func_002773D4(p->first, 0, 0));
            func_0010EFE0(p->second, D_006BB688);
            func_0010F7A8(p->second, 0, func_002773D4(p->second, 0, 0));
            p->playback->track->position = start;
        }
        D_0072C6E4 = 0;
        func_00104470(p, 1);
        D_0072DDA8 = 3;
        break;
    }
    case 2:
        return;
    case 1:
        if (func_001044B8(p, 1) >= 3.0f && !D_0072C6E4 &&
            p->value[0] == 0.0f && p->value[1] == 0.0f && p->value[2] == 0.0f) {
            char *names[6] = { D_006BC4F0, D_006BC508, D_006BC520, D_006BC538, D_006BC550, D_006BC568 };
            void *voice = p->audio + 0x12C;
            func_0010B2AC(voice, (s32)(func_001057F4() ? names[0] : names[1]));
            D_0072C6E4 = 1;
        }
        if (p->current - 1 != p->previous)
            func_0010F7A8(p->first, 0, func_002773D4(p->first, 0, 0));
        if (p->done[0] && p->done[1] && p->done[2]) {
            Playback *playback = p->playback;
            playback->start = 3.4028235e38f;
            playback->end = 3.4028235e38f;
        }
        if (end <= p->playback->track->position)
            func_001043E8(p, 3, 1);
        break;
    }
}
