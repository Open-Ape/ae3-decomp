#include "common.h"

typedef struct {
    s32 state;
    u8 pad04[8];
    s32 song;
    s32 player;
} Track;

s32 DIntr(void);
s32 EIntr(void);
s32 sh_isValid(s32);
Track *sh_getPointer(s32);
void sh_collectClass(void *);
s32 sh_next_class(void);
s32 sh_iterator(void);
s32 vab_isOpen(s32);
void vab_setVolume(s32, s32);
s32 Sg2Mod_setParam(s32, s32, s32, s32);
extern u8 D_0072C4C0[];
extern u8 D_0074B600[];
s32 D_0072C640;

s32 Sg2Sep_queueMidi(s32 id, s32 length, u8 *data)
{
    if (sh_isValid(id)) {
        Track *track = sh_getPointer(id);
        if (sh_isValid(track->player)) {
            s32 i;
            u8 *source;
            if (track->state == 0 || track->state == 2)
                return -1;
            D_0074B600[D_0072C640++] = track->player;
            D_0074B600[D_0072C640++] = length;
            source = data;
            for (i = length; i != 0; i--)
                D_0074B600[D_0072C640++] = *source++;
        }
    }
    return 0;
}

s32 Sg2Sep_setBankVolume(s32 song, s32 volume)
{
    s32 enabled;

    if (!vab_isOpen(song))
        return -1;
    vab_setVolume(song, volume);
    enabled = DIntr();
    sh_collectClass(D_0072C4C0);
    while (sh_isValid(sh_next_class())) {
        Track *track = sh_getPointer(sh_iterator());
        if (track->song == song)
            Sg2Mod_setParam(track->player, 2, volume, 0);
    }
    if (enabled)
        EIntr();
    return volume;
}
