#include "demo_stream.h"

s32 SoundStream_setCallback(void *callback);
void MemoryManager_free(void *memory);
s32 Sg2ExSt_close(struct AudioWork *work);

/* Ends the sound of the stream and frees its buffer. */
void DemoStream_freeBuffer(DemoStream *stream) {
    if (stream->buffer != NULL) {
        if (stream->hasAudio) {
            Sg2ExSt_close(stream->audioWork);
            SoundStream_setCallback(NULL);
        }
        MemoryManager_free(stream->buffer);
        stream->buffer = NULL;
    }
}
