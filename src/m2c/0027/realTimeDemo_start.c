#include "demo_player.h"

typedef struct {
    u8 a;
    s32 b;
    u8 c;
    u8 d;
    s32 e;
} Req;

extern void cameras_change(struct DemoCamera *, s32, f32);
extern s64 demoStreams_getFieldCount(void);
extern f32 motStream_getBlackInTime(void);
extern void screenFade_fromLast(f32);
extern s32 DemoStream_play(DemoStream *);
extern void screen_setOptions(Req *);

/* Begins to play the loaded demo: takes over the view, starts the stream and fades in from black or white over the
 * time set in its data. */
/* Starts the demo. */
void realTimeDemo_start(void)
{
    DemoPlayer *player;
    Req r;

    cameras_change(D_00649DB0->camera, 0, 0.0f);
    player = D_00649DB0;
    if (player->stream == 0)
        return;
    player->start = demoStreams_getFieldCount();
    player->fading = 0;
    player->length = player->stream->duration;
    screenFade_fromLast(motStream_getBlackInTime());
    DemoStream_play(player->stream);
    r.a = 0;
    r.b = 1;
    r.c = 0;
    r.d = 0;
    r.e = 0;
    screen_setOptions(&r);
}
