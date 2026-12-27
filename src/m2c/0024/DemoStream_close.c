#include "demo_stream.h"
#include "file_system.h"

_Bool FileSystem_wait(struct FileSystem *files, s32 request, u8 wait, s32 unused);
_Bool FileSystem_close(struct FileSystem *files, s32 *request, s32 file);
_Bool FileSystem_release(struct FileSystem *files, s32 request);
void DemoStream_freeBuffer(DemoStream *stream);
void MemoryManager_free(void *memory);
s32 sceSifDmaStat(s32 transfer);
s32 sceSifFreeSysMemory(void *iopMemory);
extern s32 D_006493C0;

static inline void waitForRequest(struct FileSystem *files, s32 *request)
{
    if (*request >= 0) {
        FileSystem_wait(files, *request, 1, 0);
        FileSystem_release(files, *request);
    }
}

/* Closes the stream: waits for what is still running, frees the memory and closes the file. */
s32 DemoStream_close(DemoStream *stream) {
    struct FileSystem *files;

    if (stream->state == STREAM_CLOSED)
        return 0;
    files = fileSystem();
    waitForRequest(files, &stream->audioRequest);
    waitForRequest(files, &stream->request);
    DemoStream_freeBuffer(stream);
#ifndef VERSION_SCPS_15096
    if (stream->transfer >= 0) {
        do {
        } while (sceSifDmaStat(stream->transfer) >= 0);
        stream->transfer = -1;
    }
    if (stream->iopMap != NULL) {
        sceSifFreeSysMemory(stream->iopMap);
        stream->iopMap = NULL;
    }
    if (stream->map != NULL) {
        MemoryManager_free(stream->map);
        stream->map = NULL;
    }
#endif
    if (stream->header != NULL) {
        MemoryManager_free(stream->header);
        stream->header = NULL;
    }
    if (stream->file >= 0) {
        FileSystem_close(files, &stream->request, stream->file);
        FileSystem_wait(files, stream->request, 1, 0);
        FileSystem_release(files, stream->request);
        stream->file = -1;
    }
    stream->state = STREAM_CLOSED;
    D_006493C0--;
    return 1;
}
