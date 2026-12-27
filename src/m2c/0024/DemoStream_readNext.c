#include "demo_stream.h"
#include "file_system.h"

u8 FileSystem_read(struct FileSystem *files, s32 *request, s32 file, void *memory, s32 size, s32 onIop);
void SoundStream_getBuffers(s32 *, s32 *, s32 *, s32 *);

/* Reads sound data to an address on the IOP (0: the start of the sound buffer) and then the next block. */
void DemoStream_readNext(DemoStream *stream, s32 address, s32 size) {
    s32 a, b, target, d;
    DemoBuffer **buffer;
    struct FileSystem *files;

    target = address;
    files = fileSystem();
    if (target == 0) {
        SoundStream_getBuffers(&a, &b, &target, &d);
    }
    FileSystem_read(files, &stream->audioRequest, stream->file, (void *)target, size, 1);
    if (stream->processed < stream->header->blockCount) {
        if (++stream->bufferIndex >= stream->bufferCount) {
            stream->bufferIndex = 0;
        }
        buffer = &stream->buffers[stream->bufferIndex];
        FileSystem_read(files, &stream->request, stream->file, *buffer, stream->nextSize, 0);
        stream->reading = 1;
    }
}
