// func_0024CBFC: true while one of the stream's two file requests is still running.
#include "demo_stream.h"
#include "file_system.h"

extern "C" bool func_001DA880(FileSystem *, s32, s32, s32);

extern "C" bool func_0024CBFC(DemoStream *s)
{
    FileSystem *files = fileSystem();

    bool audioBusy;
    bool busy;

    if (s->audioRequest >= 0) {
        audioBusy = !func_001DA880(files, s->audioRequest, 0, 0);
    } else {
        audioBusy = false;
    }
    if (s->request >= 0) {
        busy = !func_001DA880(files, s->request, 0, 0);
    } else {
        busy = false;
    }

    return audioBusy || busy;
}
