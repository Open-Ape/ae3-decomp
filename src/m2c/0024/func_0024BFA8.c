#include "demo_stream.h"

s32 func_0035E788(void *callback);
void func_0036EDE8(void *memory);
s32 func_003F7D58(struct AudioWork *work);

/* Ends the sound of the stream and frees its buffer. */
void func_0024BFA8(DemoStream *stream) {
    if (stream->buffer != NULL) {
        if (stream->hasAudio) {
            func_003F7D58(stream->audioWork);
            func_0035E788(NULL);
        }
        func_0036EDE8(stream->buffer);
        stream->buffer = NULL;
    }
}
