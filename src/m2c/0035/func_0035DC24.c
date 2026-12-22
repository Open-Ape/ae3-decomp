/* Per-frame state machine of a streamed sound (music or voice) slot. */
#include "common.h"

typedef struct Slot {
    s32 state;
    s32 bank;
    s32 id;
    s32 voice;
    char path[0x80];
    u8 stream[0x2E0];
    u8 active;
    u8 done;
    u8 pad372[2];
    s32 volume;
    u8 stop;
    u8 pad379[3];
    s32 x, y;
    s32 start, end;
    u8 file;
} Slot;

typedef struct Manager {
    s32 f0, f4, f8, fC, f10;
    u8 pad14[0x10];
#ifdef VERSION_SCPS_15096
    char gap24[8];
#else
    char archive[0x48];
#endif
    Slot *owner;
} Manager;

extern Manager D_00742C48;
void *func_00252E1C(void);
#ifdef VERSION_SCPS_15096
s32 func_00252D40(void *, const char *);
#else
s32 func_00252D40(void *, const char *, s32, s32);
#endif
s32 func_00252D58(void *, s32);
s32 func_00252D74(void *, s32, s32, s32, s32);
s32 func_00252D94(void *, s32);
s32 func_0035DABC(Slot *, const char *);
s32 func_0035DF30(Slot *);
s32 func_0035E27C(s32, s32, s32, s32);
s32 func_0035E788(void *);
void func_003F6B88(void *, s32);
s32 func_003F6EF8(void *, s32, s32, s32, s32, s32);
void func_003F7008(void *, void *);
void func_003F7150(void *, s32);
void func_003F7708(void *);
void func_003F7CC8(void *);
void func_003F7D58(void *);
void func_003F7E38(void *);

void func_0035DC24(Slot *s) {
    void *banks = func_00252E1C();
#ifndef VERSION_SCPS_15096
    const char *path;
#endif
    switch (s->state) {
    case 4:
        if (s->stop) {
            s->state = 0;
            break;
        }
        if (D_00742C48.owner && D_00742C48.owner != s)
            break;
#ifdef VERSION_SCPS_15096
        s->bank = func_00252D40(func_00252E1C(), s->path);
#else
        path = D_00742C48.archive;
        if (!s->file)
            path = s->path;
        s->bank = func_00252D40(func_00252E1C(), path, s->start, s->end);
#endif
        if (s->bank < 0) {
            s->state = 1;
            break;
        }
        D_00742C48.owner = s;
        s->state = 5;
        /* fall through */
    case 5:
        if (s->stop) {
            s->state = 0;
            D_00742C48.owner = NULL;
            break;
        }
        if (func_00252D74(banks, s->bank, s->voice, D_00742C48.f0, 0))
            s->state = 6;
        break;
    case 2:
        func_003F7D58(s->stream);
        /* fall through */
    case 3:
        if (s->bank >= 0) {
            if (!func_00252D94(banks, s->bank))
                break;
            func_00252D58(banks, s->bank);
            s->bank = -1;
        }
        func_0035E788(NULL);
        if (s->state == 3) {
            s->state = 0;
            D_00742C48.owner = NULL;
            break;
        }
        if (s->stop) {
            s->state = 0;
            D_00742C48.owner = NULL;
            break;
        }
        if (s->active) {
            s->state = 0;
            /* matching device: the loop note keeps the store ahead of both call arguments */
            while (0) {
            }
            func_0035DABC(s, NULL);
            func_0035DF30(s);
            func_003F7E38(s->stream);
        } else {
            s->state = 13;
            D_00742C48.owner = NULL;
        }
        break;
    case 12:
    update:
        func_003F7E38(s->stream);
        break;
    case 6:
        if (!func_00252D94(banks, s->bank))
            break;
        if (s->stop) {
            func_00252D58(func_00252E1C(), s->bank);
            s->bank = -1;
            D_00742C48.owner = NULL;
            s->state = 0;
            break;
        }
        func_003F6B88(s->stream, 0x38);
        if (func_003F6EF8(s->stream, s->voice, D_00742C48.f10, D_00742C48.fC, D_00742C48.f4, D_00742C48.f8) < 0)
            break;
        func_003F7008(s->stream, s);
        func_0035E788(func_0035E27C);
        func_003F7CC8(s->stream);
        s->state = 7;
        break;
    case 7:
        if (s->stop) {
            s->state = 12;
            func_003F7D58(s->stream);
            break;
        }
        func_003F7E38(s->stream);
        break;
    case 8:
        if (s->stop) {
            s->state = 12;
            func_003F7D58(s->stream);
            break;
        }
        if (s->done)
            func_0035DF30(s);
        func_003F7E38(s->stream);
        break;
    case 9:
        if (!s->stop) {
            func_003F7150(s->stream, s->volume);
            goto update;
        }
        /* fall through */
    case 11:
        s->state = 12;
        func_003F7708(s->stream);
        func_003F7D58(s->stream);
        break;
    case 10:
        if (s->stop) {
            s->state = 12;
            func_003F7708(s->stream);
            func_003F7D58(s->stream);
            break;
        }
        func_003F7E38(s->stream);
        break;
    case 0:
    case 1:
    case 13:
        break;
    }
}
