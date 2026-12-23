/* Sets up the MPEG decoder with its memory and the three textures, then starts the stream. */
#include "demo_handler.h"
#include "mpeg2_stream.h"

extern "C" {
extern bool D_006354D0;
extern bool D_00696D50;
extern bool D_00696D51;
extern bool D_00696D52;
extern void *D_00696D54;
extern void *D_00696D60[2];
extern s32 D_00696E88;
extern s32 D_00696E8C;
extern void *D_006981A8;
void func_0024CCBC(DemoStream *, f32);
void *func_00319CDC(s32, s32, bool, s32 *);
void func_0031A110(Mpeg2Stream *);
DemoHandler *func_0031A334(void);
f32 func_00367B10(void *, f32);
void *func_0036EDAC(s32 size, const char *file, const char *func);
s32 sceMpegCreate(u64 *, void *, s32);
s32 sceMpegInit(void);
}

void Mpeg2Stream::initialize(const char *name, int width, int height, bool interlaced)
{
#ifdef VERSION_SCPS_15096
    const s32 size = 0xFE800;
#else
    s32 size = 0x122800;
#endif
    sceMpegInit();
#ifdef VERSION_SCPS_15096
    this->height = height;
    this->width = width;
    this->interlaced = interlaced;
#else
    this->height = height;
    this->interlaced = interlaced;
    this->width = width;
#endif
    if ((height / 16) & 1)
        height += 16;
    macroblocks = (width / 16) * (height / 16);
#ifndef VERSION_SCPS_15096
    if (!D_006354D0)
        size = 0xFE800;
#endif
    work = func_0036EDAC(size, "mpeg buffer", __PRETTY_FUNCTION__);
    sceMpegCreate(decoder, work, size);
    func_0031A110(this);
    nextTime = 0;
    decodeIndex = 0;
    D_00696D60[0] = 0;
    D_00696D51 = true;
    D_00696D60[1] = 0;
    showIndex = 0;
    D_00696D50 = false;
    D_00696D52 = false;
    D_00696D54 = 0;
    for (s32 i = 0; i < 3; i++)
        pictures[i] = func_00319CDC(width, height, interlaced, &textures[i]);
    texture = -1;
    D_00696E8C = 0;
    D_00696E88 = 0;
    stream.initialize(name, true);
    func_0024CCBC(&stream, func_00367B10(D_006981A8, 1.0f));
    stream.startPosition = 0x4000;
    func_0031A334()->active = true;
}
