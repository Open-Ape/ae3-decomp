#include "mpeg2_stream.h"

extern "C" {
s32 func_00319DFC(void);
s32 func_00319E04(void);
s32 func_00319E0C(void);
s32 func_00319F04(void);
s32 func_00319F0C(void);
s32 sceMpegReset(u64 *);
s32 sceMpegAddCallback(u64 *, s32, s32 (*)(void), s32);
s32 sceMpegAddStrCallback(u64 *, s32, s32, s32 (*)(void), s32);
}

/* Resets the decoder and gives it its callbacks. */
extern "C" void func_0031A110(Mpeg2Stream *movie) {
    u64 *decoder = movie->decoder;

    sceMpegReset(decoder);
    sceMpegAddStrCallback(decoder, 0, 0, func_00319DFC, 0);
    sceMpegAddStrCallback(decoder, 2, 0, func_00319E04, 0);
    sceMpegAddCallback(decoder, 1, func_00319E0C, 0);
    sceMpegAddCallback(decoder, 4, func_00319F04, 0);
    sceMpegAddCallback(decoder, 0, func_00319F0C, 0);
}
