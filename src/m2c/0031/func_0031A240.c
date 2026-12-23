#include "mpeg2_stream.h"

void *func_0028A31C(void);
s32 func_0028A4B0(void *, s32);
s64 func_0031A514(void);
s32 sceMpegIsEnd(u64 *);
void func_00319F14(u64 *, s32, s32, s32);

/* Decodes the next picture when its time has come and chooses the texture to show. */
void func_0031A240(Mpeg2Stream *movie, s32 time) {
    u64 *decoder = movie->decoder;
    s32 index;

    if (time >= movie->nextTime) {
        if (sceMpegIsEnd(decoder) == 0) {
            void *textures = func_0028A31C();
            func_0031A514();
            func_00319F14(decoder, func_0028A4B0(textures, movie->textures[movie->decodeIndex]), movie->macroblocks,
                          movie->raw8 == 1);
            if (++movie->decodeIndex >= 3) {
                movie->decodeIndex = 0;
            }
            movie->nextTime += 2;
        } else {
            movie->texture = -1;
        }
    }
    index = movie->showIndex;
    if (index != movie->decodeIndex) {
        movie->texture = movie->textures[index];
        if (++movie->showIndex >= 3) {
            movie->showIndex = 0;
        }
    }
}
