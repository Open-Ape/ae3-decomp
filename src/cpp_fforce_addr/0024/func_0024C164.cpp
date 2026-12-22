#include "common.h"
#include "mmi.h"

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

/* Inferred from the calls at slots 0, 8 and 12 and the reader at 0024C7DC. */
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

struct DemoHeader {
    s32 magic;
    s32 preload;
    s32 duration;
    s32 pad0C;
    s32 count;
    s32 stride;
    s32 firstSize;
    u8 pad1C[0x10];
    s32 limit;
    s32 start;
};

/* Inferred from the file requests and the block reader at 0024C7DC. */
struct DemoStream {
    u8 pad00[8];
    s32 state;
    s32 id;
    s32 id10;
#ifdef VERSION_SCPS_15096
    s32 file;
    DemoHeader *header;
    void *allocation;
    void *context;
#else
    s32 file;
    s32 transfer;
    DemoHeader *header;
    void *source;
    s32 destination;
    void *allocation;
    void *context;
#endif
    void *owner;
    Buffer *buffers[3];
    void *workspace[2];
    Block *block;
    Chunk *current;
    s32 index;
    s32 pad54;
    s32 nextSize;
    s32 duration;
#ifdef VERSION_SCPS_15096
    s32 time;
#else
    s32 time;
    s32 scaled;
#endif
    s32 limit;
    s32 offset;
    s32 position;
    s32 processed;
    s32 capacity;
    bool managed;
    bool reading;
    u8 pad7E[2];
    f32 rate;
    u32 threshold;
    char path[0x100];

    void allocateBuffer();
};

struct Transfer {
    void *source;
    void *destination;
    s32 size;
    s32 flags;
};

extern "C" {
bool func_001DACF8(FileSystem *, s32 *, char *, s32, s32, s32, u8);
bool func_001DB074(FileSystem *, s32 *, char *, s32, s32, s32, s32);
s32 func_00435EA0(Transfer *, s32);
s32 func_00435E80(s32);
void func_0024CA3C(DemoStream *, s32, s32);
void func_003F7E38(void *);
s32 func_003F7780(void *, s32);
s32 func_0024B840(s32);
DemoHandler *func_00508684(C_006AF320 *, DemoHandler *);
extern s32 D_006354CC;
extern u8 D_00647930;
extern s32 D_00635480;
}

static inline void finishRequest(FileSystem *fs, DemoStream *s, s32 *result)
{
    func_001DB6A4(fs, s->id, result);
    func_001DB798(fs, s->id);
    s->id = -1;
}

#ifdef VERSION_SCPS_15096
static inline void dispatchChunk(DemoStream *s)
{
    /* matching device: compare all four words of the chunk key. */
    DemoHandler *h = 0;
    while ((h = func_00508684(&C_006AF300::Shared(), h)) != 0) {
        if (h->active && EQ128(h->key(), s->current->key)) {
            Chunk *chunk = s->current;
            h->apply(s->time, chunk->value, chunk + 1, chunk->size);
            break;
        }
    }
}

extern "C" void func_0024C164(DemoStream *s, s32 delta)
{
    s32 result;
    FileSystem *fs = fileSystem();
    switch (s->state) {
    case 0:
    case 6:
        break;
    case 1:
        if (func_001DA880(fs, s->id, 0, 0) != 1)
            break;
        finishRequest(fs, s, &result);
        if (result >= 0 && s->header->magic == 0x727473) {
            s->duration = s->header->duration;
            s->allocateBuffer();
            s->nextSize = s->header->firstSize;
            s->limit = s->header->start;
            if (!s->managed)
                func_0024CA3C(s, 0, 0);
            s->state = 2;
        } else {
            s->state = 6;
        }
        break;
    case 2:
    case 3:
        if (s->managed)
            func_003F7E38(s->owner);
        break;
    case 4:
        if (s->managed) {
            func_003F7E38(s->owner);
            if ((u32)func_003F7780(s->owner, 0) >= s->threshold)
                s->state = 5;
        }
        break;
    case 5:
retry:
        if (s->current) {
            s32 end = s->time + delta;
            while (s->position < s->block->count) {
                s32 at = s->current->value;
                if ((at < 0 ? 0 : at) >= end)
                    break;
                dispatchChunk(s);
                Chunk *chunk = s->current;
                s->current = (Chunk *)((u8 *)chunk + ((chunk->size + 15) / 16) * 16 + sizeof(Chunk));
                ++s->position;
            }
            DemoHandler *h = 0;
            while ((h = func_00508684(&C_006AF300::Shared(), h)) != 0) {
                if (h->active)
                    h->advance(s->time, delta);
            }

            s->time += delta;
            if (s->time >= s->duration)
                s->state = 6;
            if (s->time < s->offset + s->block->offset) {
                func_003F7E38(s->owner);
                break;
            }
            if (!s->managed)
                break;
            s->current = 0;
            func_003F7E38(s->owner);
            if (s->current) {
                if (s->time <= s->offset)
                    break;
                s->time -= delta;
                goto retry;
            }
            s->time -= delta;
        } else if (s->managed) {
            s->time += delta;
            func_003F7E38(s->owner);
            if (s->current)
                goto retry;
            s->time -= delta;
        }
        break;
    }
}
#else
static inline void dispatchChunk(DemoStream *s, s32 start)
{
    /* matching device: compare all four words of the chunk key. */
    DemoHandler *h = 0;
    while ((h = func_00508684(&C_006AF300::Shared(), h)) != 0) {
        if (h->active && EQ128(h->key(), s->current->key)) {
            Chunk *chunk = s->current;
            h->apply(start, chunk->value, chunk + 1, chunk->size);
            break;
        }
    }
}

/* The callbacks can change the stream, so update its clock after dispatch. */
static inline void advanceTime(DemoStream *s, s32 delta)
{
    s->time += delta;
    s->scaled = D_00635480 == 1 ? func_0024B840(s->time) : s->time;
}

/* matching device: -fforce-addr preserves the request and time field addresses. */
extern "C" void func_0024C164(DemoStream *s, s32 delta)
{
    Transfer transfer;
    s32 headerResult, dataResult, closeResult, openResult;
    FileSystem *fs = fileSystem();
    switch (s->state) {
    case 0:
    case 10:
        break;
    case 1:
        if (func_001DA880(fs, s->id, 0, 0) != 1)
            break;
        finishRequest(fs, s, &headerResult);
        if (headerResult < 0 || s->header->magic != 0x727473) {
            s->state = 10;
            break;
        }
        s->duration = s->header->duration;
        s->allocateBuffer();
        s->nextSize = s->header->firstSize;
        s->limit = s->header->start;
        if (s->header->preload) {
            s32 total = D_006354CC;
            s32 page = D_00647930 ? total - 9 : total - 4;
            func_001DACF8(fs, &s->id, s->path, s->destination, (page << 12) + 0x800, 0x1000, 1);
            s->state = 2;
        } else {
            func_001DB074(fs, &s->id, s->path, 1, 0x1B6, 0x800, 0xFFFFFFF);
            s->state = 5;
        }
        break;
    case 2:
        if (func_001DA880(fs, s->id, 0, 0) != 1)
            break;
        finishRequest(fs, s, &dataResult);
        if (dataResult < 0) {
            s->state = 10;
            break;
        }
        func_001DB074(fs, &s->id, s->path, 1, 0x1B6, s->destination, 0);
        s->state = 5;
        break;
    case 3: {
        if (func_001DA880(fs, s->id, 0, 0) != 1)
            break;
        finishRequest(fs, s, &closeResult);
        if (closeResult < 0) {
            s->state = 10;
            break;
        }
        /* matching device: a word copy keeps the invalidation before both address loads. */
        const s32 invalid = -1;
        __builtin_memcpy(&s->file, &invalid, sizeof(invalid));
        transfer.source = s->source;
        transfer.destination = (void *)s->destination;
        transfer.size = 0x1000;
        transfer.flags = 0;
        do {
            s->transfer = func_00435EA0(&transfer, 1);
        } while (!s->transfer);
        s->state = 4;
        break;
    }
    case 4:
        if (func_00435E80(s->transfer) < 0) {
            s->transfer = 0;
            func_001DB074(fs, &s->id, s->path, 1, 0x1B6, s->destination, 0);
            s->state = 5;
        }
        break;
    case 5:
        if (func_001DA880(fs, s->id, 0, 0) != 1)
            break;
        finishRequest(fs, s, &openResult);
        if (openResult < 0) {
            s->state = 10;
            break;
        }
        s->file = openResult;
        if (!s->managed)
            func_0024CA3C(s, 0, 0);
        s->state = 6;
        break;
    case 6:
    case 7:
        if (s->managed)
            func_003F7E38(s->owner);
        break;
    case 8:
        if (s->managed) {
            func_003F7E38(s->owner);
            if ((u32)func_003F7780(s->owner, 0) >= s->threshold)
                s->state = 9;
        }
        break;
    case 9: {
        /* A replacement block may need the same interval. Advance each handler only once. */
        bool first = true;
retry:
        if (s->current) {
            s32 start = s->scaled;
            s32 end = s->time + delta;
            if (D_00635480 == 1)
                end = func_0024B840(end);
            while (s->position < s->block->count) {
                s32 at = s->current->value;
                if ((at < 0 ? 0 : at) >= end)
                    break;
                dispatchChunk(s, start);
                Chunk *chunk = s->current;
                s->current = (Chunk *)((u8 *)chunk + ((chunk->size + 15) / 16) * 16 + sizeof(Chunk));
                ++s->position;
            }
            if (first) {
                DemoHandler *h = 0;
                while ((h = func_00508684(&C_006AF300::Shared(), h)) != 0) {
                    if (h->active)
                        h->advance(start, end - start);
                }
                first = false;
            }

            s32 old = s->time;
            s32 scaled = s->scaled;
            advanceTime(s, delta);
            if (s->scaled >= s->duration)
                s->state = 10;
            if (s->scaled < s->offset + s->block->offset) {
                func_003F7E38(s->owner);
                break;
            }
            if (!s->managed)
                break;
            s->current = 0;
            func_003F7E38(s->owner);
            if (s->current) {
                if (s->scaled <= s->offset)
                    break;
                s->time = old;
                s->scaled = scaled;
                goto retry;
            }
            s->time = old;
            s->scaled = scaled;
        } else if (s->managed) {
            s32 old = s->time;
            s32 scaled = s->scaled;
            advanceTime(s, delta);
            func_003F7E38(s->owner);
            if (s->current)
                goto retry;
            s->time = old;
            s->scaled = scaled;
        }
        break;
    }
    }
}
#endif
