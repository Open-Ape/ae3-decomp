#include "mpeg2_stream.h"

void *getTexDb(void);
s32 TexDb_getPixels(void *, s32);
s64 MovieSystem_getFrameFieldCount(void);
s32 sceMpegIsEnd(u64 *);
void mpeg2Stream_decodePicture(u64 *, s32, s32, s32);

/* Decodes the next picture when its time has come and chooses the texture to show. */
void Mpeg2Stream_update(Mpeg2Stream *movie, s32 time) {
    u64 *decoder = movie->decoder;
    s32 index;

    if (time >= movie->nextTime) {
        if (sceMpegIsEnd(decoder) == 0) {
            void *textures = getTexDb();
            MovieSystem_getFrameFieldCount();
            mpeg2Stream_decodePicture(decoder, TexDb_getPixels(textures, movie->textures[movie->decodeIndex]), movie->macroblocks,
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
