#include "demo_handler.h"
#include "demo_stream.h"
#include "file_system.h"
#include "name_compare.h"

extern "C" {
u8 FileSystem_getResult(FileSystem *, s32, s32 *);
bool FileSystem_release(FileSystem *, s32);
extern u128 D_006EAFF0; /* the key of the first piece of a block */
bool DemoStream_isReading(DemoStream *);
}

/* Takes the next block, once its data have arrived, and shows its pieces to the handlers. */
extern "C" void DemoStream_takeBlock(DemoStream *s, s32)
{
    FileSystem *fs = fileSystem();
    if (DemoStream_isReading(s))
        return;

    s32 result = 0;
    if (s->audioRequest >= 0) {
        FileSystem_getResult(fs, s->audioRequest, &result);
        FileSystem_release(fs, s->audioRequest);
        s->audioRequest = -1;
    }
    if (s->request >= 0) {
        FileSystem_getResult(fs, s->request, &result);
        FileSystem_release(fs, s->request);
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
    if (sameName(first->key, D_006EAFF0)) {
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
                while ((h = DemoChunkHandlerRing_next(&DemoChunkHandler::Shared(), h)) != 0) {
                    if (h->active && sameName(h->key(), chunk->key)) {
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
