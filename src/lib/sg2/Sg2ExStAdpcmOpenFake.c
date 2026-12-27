#include "common.h"

/* The fields up to 0xA0 follow Sg2ExSt_setupVoices, the tail follows Sg2ExSt_open and Sg2ExSt_runCommands. */
typedef struct {
    s32 op, arg, value;
} Command;

typedef struct {
    s32 state, reserved, flags, initial_flags;
    u8 pad10[0x18];
    s32 magic;
    u8 pad2C[0x74];
    u64 mask;
    Command queue[32];
    s32 read, write;
    u8 pad230[0x18];
    s32 total;
    u8 pad24C[0x88];
    s32 unk2D4;
} Stream;

void sg2_debugPrint(const char *file, s32 line, const char *func, const char *fmt, ...);
s32 Sg2ExSt_setupVoices(Stream *);
void *memset(void *, int, unsigned int);

s32 Sg2ExStAdpcmOpenFake(Stream *p)
{
    if (p->state != 0) {
        sg2_debugPrint("sg2exst.c", 0x11C, "Sg2ExStAdpcmOpenFake", "bad status : %x %d\n", p->state, p->state);
        return -3;
    }
    if (p->magic != 0x54535845)
        return -1;
    p->unk2D4 = 0;
    p->total = 0;
    p->mask = 0;
    p->read = 0;
    p->write = 0;
    memset(p->queue, 0, sizeof(p->queue));
    p->flags = p->initial_flags;
    if (Sg2ExSt_setupVoices(p) != 0)
        return -2;
    return 0;
}
