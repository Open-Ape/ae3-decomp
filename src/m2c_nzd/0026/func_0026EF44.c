/* The Japanese stream reads from a file on the host. The US and PAL versions replace the stream
   buffer of D_00649728 by releasing the current ones (func_0026EFF4 / func_0026EEF4),
   creating a 0x18-byte buffer over arg with func_001DD930 and setting its read position, block count (size / 6)
   and last index (-1). */
#include "common.h"

typedef struct Buf {
#ifdef VERSION_SCPS_15096
    u8 pad[0x180];
    u8 active;
    s32 pad184;
    s32 last;
    s32 fd;
#else
    s32 data;
    u32 size;
    s32 pad8;
    s32 pos;
    u32 blocks;
    s32 last;
#endif
} Buf;

typedef struct Owner {
    u8 pad[0x38];
    void *other;
    Buf *buf;
} Owner;

extern Owner *D_00649728;
void func_0026EFF4(void);
void func_0026EEF4(void);
void *_Znwj(u32);
#ifdef VERSION_SCPS_15096
int sprintf(char *, const char *, ...);
int sceOpen(const char *, int);
#else
s32 func_001DD6B0(void);
void func_001DD930(Buf *, void *, s32, s32);
#endif

void func_0026EF44(void *arg)
{
    Owner *o;
    Buf *b;
    if (D_00649728->buf)
        func_0026EFF4();
    if (D_00649728->other)
        func_0026EEF4();
    o = D_00649728;
#ifdef VERSION_SCPS_15096
    char path[128];
    b = _Znwj(sizeof(Buf));
    b->active = 0;
    b->last = -1;
    sprintf(path, "host0:%s", (const char *)arg);
    b->fd = sceOpen(path, 1);
    o->buf = b;
#else
    b = _Znwj(0x18);
    func_001DD930(b, arg, func_001DD6B0(), 0);
    o->buf = b;
    b->pos = b->data;
    b->blocks = b->size / 6;
    b->last = -1;
#endif
}
