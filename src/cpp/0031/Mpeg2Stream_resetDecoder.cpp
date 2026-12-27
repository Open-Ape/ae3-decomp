#include "mpeg2_stream.h"

extern "C" {
s32 mpeg2Stream_onVideoData(void);
s32 mpeg2Stream_onSoundData(void);
s32 mpeg2Stream_onNoData(void);
s32 mpeg2Stream_onBackground(void);
s32 mpeg2Stream_onError(void);
s32 sceMpegReset(u64 *);
s32 sceMpegAddCallback(u64 *, s32, s32 (*)(void), s32);
s32 sceMpegAddStrCallback(u64 *, s32, s32, s32 (*)(void), s32);
}

/* Resets the decoder and gives it its callbacks. */
extern "C" void Mpeg2Stream_resetDecoder(Mpeg2Stream *movie) {
    u64 *decoder = movie->decoder;

    sceMpegReset(decoder);
    sceMpegAddStrCallback(decoder, 0, 0, mpeg2Stream_onVideoData, 0);
    sceMpegAddStrCallback(decoder, 2, 0, mpeg2Stream_onSoundData, 0);
    sceMpegAddCallback(decoder, 1, mpeg2Stream_onNoData, 0);
    sceMpegAddCallback(decoder, 4, mpeg2Stream_onBackground, 0);
    sceMpegAddCallback(decoder, 0, mpeg2Stream_onError, 0);
}
