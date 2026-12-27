#include "common.h"

struct Table {
    u8 pad[0x84];
    s32 value[3];
    s32 max[3];
};

extern Table playerStatus;

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pmaxw / pminw on two ints and the low word of the result (sll x,x,0), as in src/cpp/0036/sound_getVolumeAt.cpp */
static inline v4si PMaxW(s32 a, s32 b)
{
    v4si r;
    __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

/* matching device: packed minimum. */
static inline v4si PMinW(s32 a, s32 b)
{
    v4si r;
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

/* matching device: extract the low lane. */
static inline s32 GetXi(v4si v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=r"(i) : "r"(v));
    return i;
}
extern "C" void PlayerStatus_setPellets(Table *, s32, s32);

extern "C" void player_addPellets(s32 id, s32 delta)
{
    if (id != 0) {
        /* matching device: preserve the operand order of the indexed address. */
        Table *v;
        __asm__("addu %0,%1,%2" : "=r"(v) : "r"(&playerStatus), "r"(id * 4));
        PlayerStatus_setPellets(&playerStatus, id, GetXi(PMinW(GetXi(PMaxW(v->value[0] + delta, 0)), playerStatus.max[id])));
    }
}
