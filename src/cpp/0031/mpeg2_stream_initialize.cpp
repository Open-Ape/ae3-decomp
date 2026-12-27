/* Sets up the MPEG decoder with its memory and the three textures, then starts the stream. */
#include "demo_handler.h"
#include "mpeg2_stream.h"

extern "C" {
extern bool language_isEuropean;
extern bool D_00696D50;
extern bool D_00696D51;
extern bool D_00696D52;
extern void *D_00696D54;
extern void *D_00696D60[2];
extern s32 D_00696E88;
extern s32 D_00696E8C;
extern void *D_006981A8;
void DemoStream_setVolume(DemoStream *, f32);
void *mpeg2Stream_createTim2(s32, s32, bool, s32 *);
void Mpeg2Stream_resetDecoder(Mpeg2Stream *);
DemoHandler *mpeg2VideoChunkHandler_get(void);
f32 SoundConfig_scaleDemoStreamA(void *, f32);
void *MemoryManager_allocate(s32 size, const char *file, const char *func);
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
    if (!language_isEuropean)
        size = 0xFE800;
#endif
    work = MemoryManager_allocate(size, "mpeg buffer", __PRETTY_FUNCTION__);
    sceMpegCreate(decoder, work, size);
    Mpeg2Stream_resetDecoder(this);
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
        pictures[i] = mpeg2Stream_createTim2(width, height, interlaced, &textures[i]);
    texture = -1;
    D_00696E8C = 0;
    D_00696E88 = 0;
    stream.initialize(name, true);
    DemoStream_setVolume(&stream, SoundConfig_scaleDemoStreamA(D_006981A8, 1.0f));
    stream.startPosition = 0x4000;
    mpeg2VideoChunkHandler_get()->active = true;
}
