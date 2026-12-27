// DemoStream_isReading: true while one of the stream's two file requests is still running.
#include "demo_stream.h"
#include "file_system.h"

extern "C" bool FileSystem_wait(FileSystem *, s32, s32, s32);

extern "C" bool DemoStream_isReading(DemoStream *s)
{
    FileSystem *files = fileSystem();

    bool audioBusy;
    bool busy;

    if (s->audioRequest >= 0) {
        audioBusy = !FileSystem_wait(files, s->audioRequest, 0, 0);
    } else {
        audioBusy = false;
    }
    if (s->request >= 0) {
        busy = !FileSystem_wait(files, s->request, 0, 0);
    } else {
        busy = false;
    }

    return audioBusy || busy;
}
