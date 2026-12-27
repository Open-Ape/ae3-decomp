#include "common.h"

typedef struct {
    s32 op, arg, value;
} Command;

typedef struct {
    u8 pad[8];
    s32 flags;
    u8 padC[0x9C];
    Command queue[32];
    s32 read, write;
} Stream;

void Sg2ExSt_queueCommand(Stream *s, s32 op, s32 arg, s32 value) {
    s->queue[s->write].op = op;
    s->queue[s->write].arg = arg;
    s->queue[s->write++].value = value;
    s->write %= 32;
    if (op == 1 && (s->flags & 8))
        Sg2ExSt_queueCommand(s, 8, 0, 0);
}
