#include "demo_disc.h"
#include "demo_handler.h"
#include "demo_stream.h"
#include "file_system.h"
#include "mmi.h"

/* The argument of sceSifSetDma, which takes addresses as numbers. */
struct Transfer {
    u32 source;
    u32 destination;
    s32 size;
    s32 flags;
};

extern "C" {
bool func_001DA880(FileSystem *, s32, u8, s32);
u8 func_001DB6A4(FileSystem *, s32, s32 *);
bool func_001DB798(FileSystem *, s32);
bool func_001DACF8(FileSystem *, s32 *, char *, void *, s32, s32, u8);
bool func_001DB074(FileSystem *, s32 *, char *, s32, s32, s32, s32);
s32 sceSifSetDma(Transfer *, s32);
s32 sceSifDmaStat(s32);
void func_0024CA3C(DemoStream *, s32, s32);
void func_003F7E38(AudioWork *);
s32 func_003F7780(AudioWork *, s32);
s32 func_0024B840(s32);
extern s32 D_006354CC;
extern s32 D_00635480;
}

static inline void finishRequest(FileSystem *fs, DemoStream *s, s32 *result)
{
    func_001DB6A4(fs, s->request, result);
    func_001DB798(fs, s->request);
    s->request = -1;
}

#ifdef VERSION_SCPS_15096
static inline void dispatchChunk(DemoStream *s)
{
    DemoHandler *h = 0;
    while ((h = func_00508684(&C_006AF300::Shared(), h)) != 0) {
        if (h->active && EQ128(h->key(), s->chunk->key)) {
            DemoChunk *chunk = s->chunk;
            h->onVisit(s->time, chunk->time, chunk + 1, chunk->size);
            break;
        }
    }
}

extern "C" void func_0024C164(DemoStream *s, s32 delta)
{
    s32 result;
    FileSystem *fs = fileSystem();
    switch (s->state) {
    case STREAM_CLOSED:
    case STREAM_ENDED:
        break;
    case STREAM_READING_HEADER:
        if (func_001DA880(fs, s->request, 0, 0) != 1)
            break;
        finishRequest(fs, s, &result);
        if (result >= 0 && s->header->magic == DEMO_STREAM_MAGIC) {
            s->duration = s->header->duration;
            s->allocateBuffer();
            s->nextSize = s->header->firstSize;
            s->unk68 = s->header->unk30;
            if (!s->hasAudio)
                func_0024CA3C(s, 0, 0);
            s->state = STREAM_PRELOADING;
        } else {
            s->state = STREAM_ENDED;
        }
        break;
    case STREAM_PRELOADING:
    case STREAM_READY:
        if (s->hasAudio)
            func_003F7E38(s->audioWork);
        break;
    case STREAM_STARTING:
        if (s->hasAudio) {
            func_003F7E38(s->audioWork);
            if ((u32)func_003F7780(s->audioWork, 0) >= (u32)s->startPosition)
                s->state = STREAM_PLAYING;
        }
        break;
    case STREAM_PLAYING:
retry:
        if (s->chunk) {
            s32 end = s->time + delta;
            while (s->position < s->block->count) {
                s32 at = s->chunk->time;
                if ((at < 0 ? 0 : at) >= end)
                    break;
                dispatchChunk(s);
                DemoChunk *chunk = s->chunk;
                s->chunk = (DemoChunk *)((u8 *)chunk + ((chunk->size + 15) / 16) * 16 + sizeof(DemoChunk));
                ++s->position;
            }
            DemoHandler *h = 0;
            while ((h = func_00508684(&C_006AF300::Shared(), h)) != 0) {
                if (h->active)
                    h->advance(s->time, delta);
            }

            s->time += delta;
            if (s->time >= s->duration)
                s->state = STREAM_ENDED;
            if (s->time < s->blockTime + s->block->duration) {
                func_003F7E38(s->audioWork);
                break;
            }
            if (!s->hasAudio)
                break;
            s->chunk = 0;
            func_003F7E38(s->audioWork);
            if (s->chunk) {
                if (s->time <= s->blockTime)
                    break;
                s->time -= delta;
                goto retry;
            }
            s->time -= delta;
        } else if (s->hasAudio) {
            s->time += delta;
            func_003F7E38(s->audioWork);
            if (s->chunk)
                goto retry;
            s->time -= delta;
        }
        break;
    }
}
#else
static inline void dispatchChunk(DemoStream *s, s32 start)
{
    DemoHandler *h = 0;
    while ((h = func_00508684(&C_006AF300::Shared(), h)) != 0) {
        if (h->active && EQ128(h->key(), s->chunk->key)) {
            DemoChunk *chunk = s->chunk;
            h->onVisit(start, chunk->time, chunk + 1, chunk->size);
            break;
        }
    }
}

/* The callbacks can change the stream, so update its clock after dispatch. */
static inline void advanceTime(DemoStream *s, s32 delta)
{
    s->time += delta;
    s->scaledTime = D_00635480 == 1 ? func_0024B840(s->time) : s->time;
}

/* matching device: -fforce-addr preserves the request and time field addresses. */
extern "C" void func_0024C164(DemoStream *s, s32 delta)
{
    Transfer transfer;
    s32 headerResult, dataResult, closeResult, openResult;
    FileSystem *fs = fileSystem();
    switch (s->state) {
    case STREAM_CLOSED:
    case STREAM_ENDED:
        break;
    case STREAM_READING_HEADER:
        if (func_001DA880(fs, s->request, 0, 0) != 1)
            break;
        finishRequest(fs, s, &headerResult);
        if (headerResult < 0 || s->header->magic != DEMO_STREAM_MAGIC) {
            s->state = STREAM_ENDED;
            break;
        }
        s->duration = s->header->duration;
        s->allocateBuffer();
        s->nextSize = s->header->firstSize;
        s->unk68 = s->header->unk30;
        if (s->header->hasMaps) {
            s32 language = D_006354CC;
            s32 index = isDemo() ? language - 9 : language - 4;
            func_001DACF8(fs, &s->request, s->path, s->iopMap, (index << 12) + 0x800, 0x1000, 1);
            s->state = STREAM_LOADING_MAP;
        } else {
            func_001DB074(fs, &s->request, s->path, 1, 0x1B6, 0x800, 0xFFFFFFF);
            s->state = STREAM_OPENING;
        }
        break;
    case STREAM_LOADING_MAP:
        if (func_001DA880(fs, s->request, 0, 0) != 1)
            break;
        finishRequest(fs, s, &dataResult);
        if (dataResult < 0) {
            s->state = STREAM_ENDED;
            break;
        }
        func_001DB074(fs, &s->request, s->path, 1, 0x1B6, (s32)s->iopMap, 0);
        s->state = STREAM_OPENING;
        break;
    case STREAM_CLOSING_FILE: {
        if (func_001DA880(fs, s->request, 0, 0) != 1)
            break;
        finishRequest(fs, s, &closeResult);
        if (closeResult < 0) {
            s->state = STREAM_ENDED;
            break;
        }
        s->file = -1;
        transfer.source = (u32)s->map;
        transfer.destination = (u32)s->iopMap;
        transfer.size = 0x1000;
        transfer.flags = 0;
        do {
            s->transfer = sceSifSetDma(&transfer, 1);
        } while (!s->transfer);
        s->state = STREAM_SENDING_MAP;
        break;
    }
    case STREAM_SENDING_MAP:
        if (sceSifDmaStat(s->transfer) < 0) {
            s->transfer = 0;
            func_001DB074(fs, &s->request, s->path, 1, 0x1B6, (s32)s->iopMap, 0);
            s->state = STREAM_OPENING;
        }
        break;
    case STREAM_OPENING:
        if (func_001DA880(fs, s->request, 0, 0) != 1)
            break;
        finishRequest(fs, s, &openResult);
        if (openResult < 0) {
            s->state = STREAM_ENDED;
            break;
        }
        s->file = openResult;
        if (!s->hasAudio)
            func_0024CA3C(s, 0, 0);
        s->state = STREAM_PRELOADING;
        break;
    case STREAM_PRELOADING:
    case STREAM_READY:
        if (s->hasAudio)
            func_003F7E38(s->audioWork);
        break;
    case STREAM_STARTING:
        if (s->hasAudio) {
            func_003F7E38(s->audioWork);
            if ((u32)func_003F7780(s->audioWork, 0) >= (u32)s->startPosition)
                s->state = STREAM_PLAYING;
        }
        break;
    case STREAM_PLAYING: {
        /* A replacement block may need the same interval. Advance each handler only once. */
        bool first = true;
retry:
        if (s->chunk) {
            s32 start = s->scaledTime;
            s32 end = s->time + delta;
            if (D_00635480 == 1)
                end = func_0024B840(end);
            while (s->position < s->block->count) {
                s32 at = s->chunk->time;
                if ((at < 0 ? 0 : at) >= end)
                    break;
                dispatchChunk(s, start);
                DemoChunk *chunk = s->chunk;
                s->chunk = (DemoChunk *)((u8 *)chunk + ((chunk->size + 15) / 16) * 16 + sizeof(DemoChunk));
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
            s32 scaled = s->scaledTime;
            advanceTime(s, delta);
            if (s->scaledTime >= s->duration)
                s->state = STREAM_ENDED;
            if (s->scaledTime < s->blockTime + s->block->duration) {
                func_003F7E38(s->audioWork);
                break;
            }
            if (!s->hasAudio)
                break;
            s->chunk = 0;
            func_003F7E38(s->audioWork);
            if (s->chunk) {
                if (s->scaledTime <= s->blockTime)
                    break;
                s->time = old;
                s->scaledTime = scaled;
                goto retry;
            }
            s->time = old;
            s->scaledTime = scaled;
        } else if (s->hasAudio) {
            s32 old = s->time;
            s32 scaled = s->scaledTime;
            advanceTime(s, delta);
            func_003F7E38(s->audioWork);
            if (s->chunk)
                goto retry;
            s->time = old;
            s->scaledTime = scaled;
        }
        break;
    }
    }
}
#endif
