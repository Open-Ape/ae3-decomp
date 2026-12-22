#include "common.h"

typedef struct {
    s32 op, arg, value;
} Command;

typedef struct {
    s32 state;
    s32 reserved, flags;
    u8 padC[0x9C];
    Command queue[32];
    s32 read, write;
    u8 pad230[0x10];
    s32 loop_start;
    s32 unk244;
    s32 total;
} Stream;

void func_00403BA8(const char *file, s32 line, const char *func, const char *fmt, ...);
s32 Sg2ExStAdpcmPlay(Stream *);
s32 func_003F7708(Stream *);
void func_003F7850(Stream *, s32, s32, s32);

/* matching device: declared s32 without a return value. Callers ignore it (func_003F7A18 declares it void), but with a
   void function the call of Sg2ExStAdpcmPlay becomes a tail jump. */
s32 ____StatusWork(Stream *s)
{
    switch (s->state & ~0x8000) {
    case 2: {
        s32 op = s->queue[s->read].op;
        s32 ready = 0;

        if (s->flags & 0x10) {
            if (op == 0x10)
                ready = 1;
        } else if (s->flags & 8) {
            if (op == 8)
                ready = 1;
        } else {
            ready = op == 1;
        }
        if (ready) {
            func_00403BA8("sg2exst.c", 0x46D, "____StatusWork", "not SG_EXST_STATUS_PRELOAD_END\n");
            s->state = 8;
            if (s->flags & 4)
                Sg2ExStAdpcmPlay(s);
        }
        break;
    }
    case 0x10:
        break;
    case 0x20:
        s->state = 0x10;
        s->total = s->loop_start;
        break;
    case 0x40:
        func_003F7708(s);
        if (!(s->flags & 2)) {
            func_003F7850(s, 4, 0, 0);
            s->flags |= 2;
        }
        break;
    }
}
