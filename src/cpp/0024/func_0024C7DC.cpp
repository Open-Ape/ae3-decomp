#include "demo_handler.h"
#include "demo_stream.h"
#include "file_system.h"
#include "mmi.h"

extern "C" {
u8 func_001DB6A4(FileSystem *, s32, s32 *);
bool func_001DB798(FileSystem *, s32);
extern u128 D_006EAFF0; /* the key of the first piece of a block */
bool func_0024CBFC(DemoStream *);
}

/* Takes the next block, once its data have arrived, and shows its pieces to the handlers. */
extern "C" void func_0024C7DC(DemoStream *s, s32)
{
    FileSystem *fs = fileSystem();
    if (func_0024CBFC(s))
        return;

    s32 result = 0;
    if (s->audioRequest >= 0) {
        func_001DB6A4(fs, s->audioRequest, &result);
        func_001DB798(fs, s->audioRequest);
        s->audioRequest = -1;
    }
    if (s->request >= 0) {
        func_001DB6A4(fs, s->request, &result);
        func_001DB798(fs, s->request);
        s->request = -1;
    }
    if (result < 0) {
        s->state = STREAM_ENDED;
        return;
    }
    if (s->processed >= s->header->blockCount)
        return;

    DemoBuffer **slot = &s->buffers[s->bufferIndex];
    DemoBuffer *buffer = *slot;
    DemoChunk *first = &buffer->first;
    s->chunk = first;
    if (EQ128(first->key, D_006EAFF0)) {
        s->block = &buffer->block;
        s->blockTime = first->time;
        s->chunk = (DemoChunk *)((u8 *)s->block + first->size);
        s->nextSize = buffer->block.nextSize;
        s->position = 0;
        DemoChunk *chunk = s->chunk;
        s32 i = 0;
        if (buffer->block.count > 0) {
            do {
                DemoHandler *h = 0;
                while ((h = func_00508684(&C_006AF300::Shared(), h)) != 0) {
                    if (h->active && EQ128(h->key(), chunk->key)) {
                        h->read(chunk->time, chunk + 1, chunk->size);
                        break;
                    }
                }
                chunk = (DemoChunk *)((u8 *)chunk + ((chunk->size + 15) / 16) * 16 + sizeof(DemoChunk));
            } while (++i < s->block->count);
        }
        ++s->processed;
    } else {
        s->nextSize = 0;
        s->state = STREAM_ENDED;
    }
    s->unk68 = s->header->unk2C;
}
