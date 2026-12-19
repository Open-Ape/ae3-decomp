#include "common.h"

extern u8 D_00771798[];
extern s8 D_0072C7A0;

void *func_00252E1C(void);
s32 func_00252DB0(void *, s32);
void func_0049A688(void *);
void func_001DB498(void *, s32 *, s32, s32);
void func_001DA880(void *, s32, s32, s32);
void func_001DB798(void *, s32);
s32 func_003F76E0(void *);
s32 Sg2ExStAdpcmPlay(void *);
void func_003F7590(void *, s32);
void func_003F7150(void *, s32);

typedef struct {
    s32 state;
    s32 bank;
    s32 id;
    u8 pad0C[0x84];
    u8 stream[0x2E0];
    u8 active;
    u8 done;
    u8 pad372[2];
    s32 volume;
} Slot;

s32 func_0035DF30(Slot *s)
{
    s32 flags;

    switch (s->state) {
    case 10:
        flags = func_00252DB0(func_00252E1C(), s->bank);
        if (!D_0072C7A0) {
            func_0049A688(D_00771798);
            D_0072C7A0 = 1;
        }
        func_001DB498(D_00771798, &s->id, flags, 0);
        func_001DA880(D_00771798, s->id, 1, 0);
        func_001DB798(D_00771798, s->id);
        if (func_003F76E0(s->stream))
            break;
        s->state = 9;
        return 1;
    case 0:
    case 1:
    case 2:
    case 3:
    case 11:
    case 12:
    case 13:
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        s->done = 1;
        return 1;
    default:
        if (Sg2ExStAdpcmPlay(s->stream)) {
            s->done = 1;
            return 1;
        }
        func_003F7590(s->stream, 100);
        func_003F7150(s->stream, s->volume);
        s->state = 9;
        return 1;
    }
    return 0;
}
