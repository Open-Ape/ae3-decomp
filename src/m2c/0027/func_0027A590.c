#include "demo_player.h"

typedef struct {
    u8 a;
    s32 b;
    u8 c;
    u8 d;
    s32 e;
} Req;

extern void func_0020BC3C(struct DemoCamera *, s32, f32);
extern s64 func_0024CEB0(void);
extern f32 func_00266E38(void);
extern void func_0026CF50(f32);
extern s32 func_0024CB38(DemoStream *);
extern void func_00284230(Req *);

/* Starts the demo. */
void func_0027A590(void)
{
    DemoPlayer *player;
    Req r;

    func_0020BC3C(D_00649DB0->camera, 0, 0.0f);
    player = D_00649DB0;
    if (player->stream == 0)
        return;
    player->start = func_0024CEB0();
    player->fading = 0;
    player->length = player->stream->duration;
    func_0026CF50(func_00266E38());
    func_0024CB38(player->stream);
    r.a = 0;
    r.b = 1;
    r.c = 0;
    r.d = 0;
    r.e = 0;
    func_00284230(&r);
}
