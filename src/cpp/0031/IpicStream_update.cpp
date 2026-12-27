#include "common.h"

struct FileSystem;

extern "C" {
extern s8 theFileSystemExists;
extern FileSystem theFileSystem;
void FileSystem_construct(FileSystem *);
bool FileSystem_wait(FileSystem *, s32, u8, s32);
u8 FileSystem_getResult(FileSystem *, s32, s32 *);
bool FileSystem_release(FileSystem *, s32);
}

static inline FileSystem *fileSystem()
{
    if (!theFileSystemExists) {
        FileSystem_construct(&theFileSystem);
        theFileSystemExists = 1;
    }
    return &theFileSystem;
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
void IpicStream_readNext(IpicStream *, s32);
void IpicStream_takeBlock(IpicStream *, s32);
void Sg2ExSt_update(void *);
s32 ipicStream_countOpenJobs(s32 *, s32);
void ipicStream_releaseJobs(s32 *, s32);
s32 ipicStream_queuePicture(Frame *, void *, s32, s32 *, u8);
}

/* matching device: the job index is added to a base four bytes into the stream. */
#define JOB_AT(base, index) (*(s32 **)(((index) * 4 + (base)) + 0x40))

/* Moves a stream on by one frame: checks the header, loads in advance, and decodes the next picture while it plays,
 * slow films only in every second frame. */
extern "C" void IpicStream_update(IpicStream *s)
{
    FileSystem *fs = fileSystem();
    switch (s->state) {
    case 0:
    case 3:
    case 5:
        break;
    case 1: {
        if (FileSystem_wait(fs, s->id0C, 0, 0) != 1)
            break;
        s32 result;
        FileSystem_getResult(fs, s->id0C, &result);
        FileSystem_release(fs, s->id0C);
        s->id0C = -1;
        if (result < 0 || s->header->magic != 0x6D7069) {
            s->state = 5;
            break;
        }
        s->allocateBuffer();
        s->dataSize = s->header->dataSize;
        s->readSize = s->header->readSize;
        if (!s->managed)
            IpicStream_readNext(s, 0);
        s->state = 2;
        break;
    }
    case 2:
        if (s->managed)
            Sg2ExSt_update(s->owner);
        if (s->id0C >= 0 && FileSystem_wait(fs, s->id10, 0, 0) == 1 &&
            FileSystem_wait(fs, s->id0C, 0, 0) == 1)
            s->state = 3;
        break;
    case 4:
        if (s->count) {
            if (s->header->rate < 5994 && (u8)(++s->ticks & 1))
                break;
            u8 *base = (u8 *)s + 4;
            if (*JOB_AT(base, s->index ^ 1) >= 0) {
                if (ipicStream_countOpenJobs(JOB_AT(base, s->index ^ 1), s->count))
                    break;
                ipicStream_releaseJobs(JOB_AT(base, s->index ^ 1), s->count);
                s->count = 0;
            }
            s->ticks = 0;
            s->index ^= 1;
            s->ready = true;
            if (!s->frame->last) {
                s->frame = (Frame *)((u8 *)s->frame + s->frame->size);
                /* matching device: keep the stream first in the buffer address sum. */
                s->count = ipicStream_queuePicture(s->frame,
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
            Sg2ExSt_update(s->owner);
        else
            IpicStream_takeBlock(s, 0);
        break;
    }
}
