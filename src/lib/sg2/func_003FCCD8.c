#include "common.h"

typedef struct {
    s32 state;
    u8 pad04[8];
    s32 song;
    s32 player;
} Track;

s32 DIntr(void);
s32 func_0043FBF0(void);
s32 func_00403808(s32);
Track *func_00403410(s32);
void func_00403118(void *);
s32 sh_next_class(void);
s32 sh_iterator(void);
s32 func_00402AB0(s32);
void func_00402DF8(s32, s32);
s32 func_003F9158(s32, s32, s32, s32);
extern u8 D_0072C4C0[];
extern u8 D_0074B600[];
s32 D_0072C640;

s32 func_003FCCD8(s32 id, s32 length, u8 *data)
{
    if (func_00403808(id)) {
        Track *track = func_00403410(id);
        if (func_00403808(track->player)) {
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

s32 func_003FCDB8(s32 song, s32 volume)
{
    s32 enabled;

    if (!func_00402AB0(song))
        return -1;
    func_00402DF8(song, volume);
    enabled = DIntr();
    func_00403118(D_0072C4C0);
    while (func_00403808(sh_next_class())) {
        Track *track = func_00403410(sh_iterator());
        if (track->song == song)
            func_003F9158(track->player, 2, volume, 0);
    }
    if (enabled)
        func_0043FBF0();
    return volume;
}
