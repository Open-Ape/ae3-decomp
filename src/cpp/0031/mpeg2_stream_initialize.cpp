/* Sets up the MPEG decoder with its work buffer and frame textures, then starts the stream.
 * Names and layouts are inferred. */
#include "common.h"

struct Texture;

struct Decoder {
    u8 data[0x48];
};

struct MovieState {
    u8 unk0[0xC];
    bool playing;
};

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
void func_0024CCBC(void *, f32);
Texture *func_00319CDC(s32, s32, bool, s32 *);
void func_0031A110(void *);
MovieState *func_0031A334(void);
f32 func_00367B10(void *, f32);
void *func_0036EDAC(s32 size, const char *file, const char *func);
s32 sceMpegCreate(Decoder *, void *, s32);
s32 sceMpegInit(void);
}

struct DemoStream {
#ifdef VERSION_SCPS_15096
    /* The older class does not keep the path. */
    u8 unk0[0x74];
    s32 loop;
#else
    u8 unk0[0x84];
    s32 loop;
    char path[256];
#endif

    bool initialize(const char *, bool);
};

struct Mpeg2Stream : DemoStream {
    void *work;
    s32 unk18C;
    Decoder decoder;
    s32 sizes[3];
    Texture *textures[3];
    s32 unk1F0;
    s32 unk1F4;
    s32 unk1F8;
    s32 unk1FC;
    s32 texture;
    s32 width;
    s32 height;
    s32 blocks;
    bool interlaced;

    void initialize(const char *, int, int, bool);
};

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
    blocks = (width / 16) * (height / 16);
#ifndef VERSION_SCPS_15096
    if (!D_006354D0)
        size = 0xFE800;
#endif
    work = func_0036EDAC(size, "mpeg buffer", __PRETTY_FUNCTION__);
    sceMpegCreate(&decoder, work, size);
    func_0031A110(this);
    unk1F8 = 0;
    unk1F0 = 0;
    D_00696D60[0] = 0;
    D_00696D51 = true;
    D_00696D60[1] = 0;
    unk1F4 = 0;
    D_00696D50 = false;
    D_00696D52 = false;
    D_00696D54 = 0;
    for (s32 i = 0; i < 3; i++)
        textures[i] = func_00319CDC(width, height, interlaced, &sizes[i]);
    texture = -1;
    D_00696E8C = 0;
    D_00696E88 = 0;
    DemoStream::initialize(name, true);
    func_0024CCBC(this, func_00367B10(D_006981A8, 1.0f));
    loop = 0x4000;
    func_0031A334()->playing = true;
}
