#include "mpeg2_stream.h"

s32 DemoStream_close(DemoStream *);
void mpeg2Stream_deleteTim2(void *, s32);
void sceMpegDelete(u64 *);
void MemoryManager_free(void *);
void *mpeg2VideoChunkHandler_get(void);
extern void *D_00696D60;

/* Closes the movie: the stream, the three textures and the decoder. */
void Mpeg2Stream_close(Mpeg2Stream *movie) {
    s32 i;

    DemoStream_close(&movie->stream);
    for (i = 0; i < 3; i++) {
        mpeg2Stream_deleteTim2(movie->pictures[i], movie->textures[i]);
    }
    sceMpegDelete(movie->decoder);
    MemoryManager_free(movie->work);
    if (D_00696D60 != 0) {
        MemoryManager_free(D_00696D60);
    }
    *((u8 *)mpeg2VideoChunkHandler_get() + 0xC) = 0;
}
