#include "mpeg2_stream.h"

s32 func_0024BFF8(DemoStream *);
void func_00319DB8(void *, s32);
void sceMpegDelete(u64 *);
void func_0036EDE8(void *);
void *func_0031A334(void);
extern void *D_00696D60;

/* Closes the movie: the stream, the three textures and the decoder. */
void func_0031A1B4(Mpeg2Stream *movie) {
    s32 i;

    func_0024BFF8(&movie->stream);
    for (i = 0; i < 3; i++) {
        func_00319DB8(movie->pictures[i], movie->textures[i]);
    }
    sceMpegDelete(movie->decoder);
    func_0036EDE8(movie->work);
    if (D_00696D60 != 0) {
        func_0036EDE8(D_00696D60);
    }
    *((u8 *)func_0031A334() + 0xC) = 0;
}
