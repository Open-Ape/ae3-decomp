#include "demo_stream.h"
#include "file_system.h"

_Bool func_001DA880(struct FileSystem *files, s32 request, u8 wait, s32 unused);
_Bool func_001DB164(struct FileSystem *files, s32 *request, s32 file);
_Bool func_001DB798(struct FileSystem *files, s32 request);
void func_0024BFA8(DemoStream *stream);
void func_0036EDE8(void *memory);
s32 sceSifDmaStat(s32 transfer);
s32 sceSifFreeSysMemory(void *iopMemory);
extern s32 D_006493C0;

static inline void waitForRequest(struct FileSystem *files, s32 *request)
{
    if (*request >= 0) {
        func_001DA880(files, *request, 1, 0);
        func_001DB798(files, *request);
    }
}

/* Closes the stream: waits for what is still running, frees the memory and closes the file. */
s32 func_0024BFF8(DemoStream *stream) {
    struct FileSystem *files;

    if (stream->state == STREAM_CLOSED)
        return 0;
    files = fileSystem();
    waitForRequest(files, &stream->audioRequest);
    waitForRequest(files, &stream->request);
    func_0024BFA8(stream);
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
        func_0036EDE8(stream->map);
        stream->map = NULL;
    }
#endif
    if (stream->header != NULL) {
        func_0036EDE8(stream->header);
        stream->header = NULL;
    }
    if (stream->file >= 0) {
        func_001DB164(files, &stream->request, stream->file);
        func_001DA880(files, stream->request, 1, 0);
        func_001DB798(files, stream->request);
        stream->file = -1;
    }
    stream->state = STREAM_CLOSED;
    D_006493C0--;
    return 1;
}
