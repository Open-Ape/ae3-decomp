#include "common.h"

struct FileSystem;

extern "C" {
extern s8 D_0072C7A0;
extern FileSystem D_00771798;
void func_0049A688(FileSystem *);
bool func_001DA880(FileSystem *, s32, u8, s32);
u8 func_001DB6A4(FileSystem *, s32, s32 *);
bool func_001DB798(FileSystem *, s32);
}

static inline FileSystem *fileSystem()
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    return &D_00771798;
}

/* Layout inferred from the header check, buffer swap and read in 00319344. */
struct IpicHeader {
    s32 magic;
    s32 pad04[2];
    s32 rate;
    u8 pad10[0x18];
    s32 dataSize;
    u8 pad2C[0x14];
    s32 readSize;
};

struct Frame {
    s32 size;
    s32 last;
    s32 more;
};

struct IpicStream {
    s32 pad00[2];
    s32 state;
    s32 id0C;
    s32 id10;
    s32 pad14;
    IpicHeader *header;
    s32 pad1C[2];
    void *owner;
    Frame *frame;
    u8 pad2C[0xC];
    void *buffers[2];
    s32 index;
    s32 *jobs[2];
    s32 count;
    s32 pad50;
    s32 dataSize;
    s32 ticks;
    s32 readSize;
    bool managed;
    u8 pad61;
    u8 mode;
    bool ready;
    void allocateBuffer();
};

extern "C" {
void func_003194B4(IpicStream *, s32);
void func_00319344(IpicStream *, s32);
void func_003F7E38(void *);
s32 func_00318750(s32 *, s32);
void func_003187B0(s32 *, s32);
s32 func_003185C0(Frame *, void *, s32, s32 *, u8);
}

/* matching device: the job index is added to a base four bytes into the stream. */
#define JOB_AT(base, index) (*(s32 **)(((index) * 4 + (base)) + 0x40))

extern "C" void func_00319098(IpicStream *s)
{
    FileSystem *fs = fileSystem();
    switch (s->state) {
    case 0:
    case 3:
    case 5:
        break;
    case 1: {
        if (func_001DA880(fs, s->id0C, 0, 0) != 1)
            break;
        s32 result;
        func_001DB6A4(fs, s->id0C, &result);
        func_001DB798(fs, s->id0C);
        s->id0C = -1;
        if (result < 0 || s->header->magic != 0x6D7069) {
            s->state = 5;
            break;
        }
        s->allocateBuffer();
        s->dataSize = s->header->dataSize;
        s->readSize = s->header->readSize;
        if (!s->managed)
            func_003194B4(s, 0);
        s->state = 2;
        break;
    }
    case 2:
        if (s->managed)
            func_003F7E38(s->owner);
        if (s->id0C >= 0 && func_001DA880(fs, s->id10, 0, 0) == 1 &&
            func_001DA880(fs, s->id0C, 0, 0) == 1)
            s->state = 3;
        break;
    case 4:
        if (s->count) {
            if (s->header->rate < 5994 && (u8)(++s->ticks & 1))
                break;
            u8 *base = (u8 *)s + 4;
            if (*JOB_AT(base, s->index ^ 1) >= 0) {
                if (func_00318750(JOB_AT(base, s->index ^ 1), s->count))
                    break;
                func_003187B0(JOB_AT(base, s->index ^ 1), s->count);
                s->count = 0;
            }
            s->ticks = 0;
            s->index ^= 1;
            s->ready = true;
            if (!s->frame->last) {
                s->frame = (Frame *)((u8 *)s->frame + s->frame->size);
                /* matching device: keep the stream first in the buffer address sum. */
                s->count = func_003185C0(s->frame,
                                         *(void **)((u8 *)s + ((s->index ^ 1) << 2) + 0x38),
                                         16, JOB_AT(base, s->index), s->mode);
                break;
            }
            if (!s->frame->more) {
                s->ready = false;
                s->state = 5;
                break;
            }
        }
        if (s->managed)
            func_003F7E38(s->owner);
        else
            func_00319344(s, 0);
        break;
    }
}
