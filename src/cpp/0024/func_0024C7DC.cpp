#include "common.h"
#include "mmi.h"

struct FileSystem;

extern "C" {
extern s8 D_0072C7A0;
extern FileSystem D_00771798;
void func_0049A688(FileSystem *);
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

/* The registry and flag follow the constructor at 0024B864. */
struct C_006AF320 {
    C_006AF320() : unk4(0) {}
    virtual void f0();
    s32 unk4;
};

struct C_006AF300 {
    C_006AF300();
    virtual void f0();
    s32 unk4;
    s32 unk8;
    bool unkC;
    static C_006AF320 &Shared()
    {
        static C_006AF320 s;
        return s;
    }
};

/* The first two virtual calls are here. The other slots appear in 0024C164. */
struct DemoHandler {
    virtual u128 key();
    virtual void read(s32, void *, s32);
    virtual void apply(s32, s32, void *, s32);
    virtual void advance(s32, s32);
    s32 links[2];
    bool active;
};

struct Chunk {
    u128 key;
    s32 value;
    s32 size;
    s32 pad[2];
};

struct Block {
    s32 offset;
    s32 count;
    s32 nextSize;
};

struct Buffer {
    Chunk header;
    Block block;
};

struct StreamInfo {
    u8 pad[0x10];
    s32 count;
    u8 pad14[0x18];
    s32 limit;
};

/* Field meanings inferred from the two reads and buffer rotation in 0024CA3C. */
struct StreamTask {
    u8 pad[8];
    s32 state;
    s32 id0C;
    s32 id10;
#ifdef VERSION_SCPS_15096
    u8 pad14[4];
    StreamInfo *info;
    u8 pad1C[0xC];
#else
    u8 pad14[8];
    StreamInfo *info;
    u8 pad20[0x14];
#endif
    Buffer *buffers[3];
    void *workspace[2];
    Block *block;
    Chunk *current;
    s32 index;
    s32 pad54;
    s32 nextSize;
#ifdef VERSION_SCPS_15096
    u8 pad50[8];
#else
    u8 pad5C[0xC];
#endif
    s32 limit;
    s32 offset;
    s32 position;
    s32 processed;
    s32 capacity;
};

extern "C" {
extern u128 D_006EAFF0;
DemoHandler *func_00508684(C_006AF320 *, DemoHandler *);
bool func_0024CBFC(StreamTask *);
}

extern "C" void func_0024C7DC(StreamTask *t, s32)
{
    FileSystem *fs = fileSystem();
    if (func_0024CBFC(t))
        return;

    s32 result = 0;
    if (t->id10 >= 0) {
        func_001DB6A4(fs, t->id10, &result);
        func_001DB798(fs, t->id10);
        t->id10 = -1;
    }
    if (t->id0C >= 0) {
        func_001DB6A4(fs, t->id0C, &result);
        func_001DB798(fs, t->id0C);
        t->id0C = -1;
    }
    if (result < 0) {
#ifdef VERSION_SCPS_15096
        t->state = 6;
#else
        t->state = 10;
#endif
        return;
    }
    if (t->processed >= t->info->count)
        return;

    /* matching device: byte indexing keeps the task base first in the address sum. */
#ifdef VERSION_SCPS_15096
    Buffer *buffer = *(Buffer **)((u8 *)t + (t->index << 2) + 0x28);
#else
    Buffer *buffer = *(Buffer **)((u8 *)t + (t->index << 2) + 0x34);
#endif
    Chunk *header = &buffer->header;
    t->current = header;
    /* matching device: use the packed comparison for both 128-bit keys. */
    if (EQ128(header->key, D_006EAFF0)) {
        t->block = &buffer->block;
        t->offset = header->value;
        t->current = (Chunk *)((u8 *)t->block + header->size);
        t->nextSize = buffer->block.nextSize;
        t->position = 0;
        Chunk *chunk = t->current;
        s32 i = 0;
        if (buffer->block.count > 0) {
            do {
                DemoHandler *h = 0;
                while ((h = func_00508684(&C_006AF300::Shared(), h)) != 0) {
                    if (h->active && EQ128(h->key(), chunk->key)) {
                        h->read(chunk->value, chunk + 1, chunk->size);
                        break;
                    }
                }
                chunk = (Chunk *)((u8 *)chunk + ((chunk->size + 15) / 16) * 16 + sizeof(Chunk));
            } while (++i < t->block->count);
        }
        ++t->processed;
    } else {
        t->nextSize = 0;
#ifdef VERSION_SCPS_15096
        t->state = 6;
#else
        t->state = 10;
#endif
    }
    t->limit = t->info->limit;
}
