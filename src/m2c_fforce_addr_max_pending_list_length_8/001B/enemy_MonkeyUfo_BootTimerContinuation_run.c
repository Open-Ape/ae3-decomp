#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4si a, b; } Pair;
typedef struct { u8 pad[0x40]; v4si value; } Source;
typedef struct {
    u8 pad[0x34];
    Source *source;
    u8 pad38[0x6C4];
    s32 field6FC;
    u8 pad700[0x13];
    u8 flag713;
    u8 pad714[0x1248];
    s32 field195C;
} Object;

extern const Pair D_006D5250;
s32 enemySound_playAt(s32 *, Pair *, v4si *, f32);
s32 zak_ape_ufo_Machine_dispatch(Object *, s32);

/* When the startup ascent ends, the UFO stops climbing, allows hit reactions again, starts its flight sound and
 * requests idle. */
/* matching device: -fforce-addr and max-pending-list-length=8 keep the three stack stores together. */
void enemy_MonkeyUfo_BootTimerContinuation_run(void *arg0, void *arg1, Object *p)
{
    v4si value;
    Pair pair;
    v4si first = D_006D5250.a, second = D_006D5250.b;
    f32 scale = 1.0f;
    /* matching device: retain the loaded vector in t7 until after both halves of the pair. */
    register v4si vec asm("t7") = p->source->value;

    pair.a = first;
    pair.b = second;
    value = vec;
    p->flag713 = 0;
    enemySound_playAt(&p->field195C, &pair, &value, scale);
    p->field6FC = 0;
    zak_ape_ufo_Machine_dispatch(p, 5);
}
