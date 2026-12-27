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

void sg2_debugPrint(const char *file, s32 line, const char *func, const char *fmt, ...);
s32 Sg2ExStAdpcmPlay(Stream *);
s32 Sg2ExSt_stop(Stream *);
void Sg2ExSt_queueCommand(Stream *, s32, s32, s32);

void ____StatusWork(Stream *s)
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
            sg2_debugPrint("sg2exst.c", 0x46D, "____StatusWork", "not SG_EXST_STATUS_PRELOAD_END\n");
            s->state = 8;
            if (s->flags & 4) {
                Sg2ExStAdpcmPlay(s);
                /* matching device: keeps the last call from becoming a tail jump. */
                __asm__("");
            }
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
        Sg2ExSt_stop(s);
        if (!(s->flags & 2)) {
            Sg2ExSt_queueCommand(s, 4, 0, 0);
            s->flags |= 2;
        }
        break;
    }
}
