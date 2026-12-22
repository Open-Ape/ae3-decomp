/* matching device: -fforce-addr keeps the address of each table entry in a register. */
/* A demo stream reads blocks from a file into a ring of buffers. It can also play sound from the same file.
 * Names and layouts are inferred. */
#include "common.h"

struct AudioWork;

/* The file manager is a function-local static; its constructor runs on the first use. */
struct Mgr {
    Mgr();
    static Mgr &instance()
    {
        static Mgr s;
        return s;
    }
};

/* Header of a raw audio stream ("EXST"). */
struct AudioHeader {
    u32 magic;
    s32 channels;
    s32 rate;
    s32 loops;
    s32 loopStart;
    s32 loopEnd;
    s32 left[8];
    s32 right[8];
    s32 unk58[8];
};

/* First sector of the file. */
struct StreamInfo {
    u8 unk0[0x14];
    s32 blockSize;
    u8 unk18[8];
    s32 rate;
    s32 channels;
    u8 unk28[0xC];
    s32 audioSize;
};

struct DemoStream {
    u8 unk0[8];
    s32 state;
    s32 id0C;
    s32 id10;
#ifdef VERSION_SCPS_15096
    s32 id14;
    StreamInfo *info;
    u8 *buffer;
#else
    s32 id14;
    s32 id18;
    StreamInfo *info;
    void *map;
    void *iopBuffer;
    u8 *buffer;
#endif
    AudioHeader *audioHeader;
    AudioWork *audioWork;
    u8 *buffers[3];
    u8 *workspace[2];
    void *block;
    void *current;
    s32 index;
    s32 unk54;
    s32 nextSize;
#ifdef VERSION_SCPS_15096
    s32 unk5C;
    s32 unk60;
#else
    s32 unk5C;
    s32 unk60;
    s32 unk64;
#endif
    s32 limit;
    s32 offset;
    s32 position;
    s32 processed;
    s32 capacity;
    bool hasAudio;
    bool reading;
    f32 volume;
    s32 loop;
#ifndef VERSION_SCPS_15096
    char path[256];
#endif

    bool initialize(const char *, bool);
    void allocateBuffer();
};

extern "C" {
extern s32 D_006493C0;
#ifdef VERSION_SCPS_15096
bool func_001DB074(Mgr *, s32 *, const char *, s32, s32);
bool func_001DA880(Mgr *, s32, u8, s32);
u8 func_001DB6A4(Mgr *, s32, s32 *);
bool func_001DB798(Mgr *, s32);
u8 func_001DB31C(Mgr *, s32 *, s32, void *, s32, s32);
#else
bool func_001DACF8(Mgr *, s32 *, const char *, void *, s32, s32, bool);
#endif
s32 func_0024CD04(s32, u32, s32, s32);
void func_0035E75C(s32 *, s32 *, s32 *, s32 *);
s32 func_0035E788(s32 (*)(s32, u32, s32, s32));
void *func_0036EDAC(s32 size, const char *file, const char *func);
void func_003F6B88(AudioWork *, s32);
s32 func_003F6EF8(AudioWork *, AudioHeader *, s32, s32, s32, s32);
s32 func_003F7008(AudioWork *, void *);
s32 func_003F7CC8(AudioWork *);
void *sceSifAllocSysMemory(s32, u32, void *);
s32 snprintf(char *, u32, const char *, ...);
}

#ifdef VERSION_SCPS_15096
bool DemoStream::initialize(const char *name, bool large)
{
    if (state)
        return false;
    info = 0;
    buffer = 0;
    unk5C = 0;
    unk60 = 0;
    id10 = -1;
    id0C = -1;
    id14 = -1;
    index = 0;
    unk54 = 0;
    D_006493C0++;
    volume = 1.0f;
    capacity = large ? 3 : 2;
    loop = 0x4000;
    block = 0;
    current = 0;
    processed = 0;
    reading = false;
    Mgr *files = &Mgr::instance();
    func_001DB074(files, &id0C, name, 1, 0x1B6);
    func_001DA880(files, id0C, 1, 0);
    s32 file;
    func_001DB6A4(files, id0C, &file);
    func_001DB798(files, id0C);
    if (file < 0)
        return false;
    id14 = file;
    state = 1;
    info = (StreamInfo *)func_0036EDAC(0x800, "str header", __PRETTY_FUNCTION__);
    func_001DB31C(files, &id0C, id14, info, 0x800, 0);
    return true;
}
#else
bool DemoStream::initialize(const char *name, bool large)
{
    if (state)
        return false;
    info = 0;
    map = 0;
    unk5C = 0;
    unk60 = 0;
    unk64 = 0;
    id10 = -1;
    id0C = -1;
    id14 = -1;
    id18 = -1;
    index = 0;
    unk54 = 0;
    D_006493C0++;
    volume = 1.0f;
    capacity = large ? 3 : 2;
    loop = 0x4000;
    iopBuffer = 0;
    buffer = 0;
    block = 0;
    current = 0;
    processed = 0;
    reading = false;
    Mgr *files = &Mgr::instance();
    snprintf(path, sizeof(path), name);
    state = 1;
    info = (StreamInfo *)func_0036EDAC(0x800, "str header", __PRETTY_FUNCTION__);
    map = func_0036EDAC(0x1000, "str map", __PRETTY_FUNCTION__);
    iopBuffer = sceSifAllocSysMemory(0, 0x1000, 0);
    func_001DACF8(files, &id0C, name, info, 0, 0x800, false);
    return true;
}
#endif

void DemoStream::allocateBuffer()
{
    if (buffer)
        return;

    s32 audioOffset = 0;
    s32 size = info->blockSize * capacity;
    size = (size + 127) / 128 * 128;
    size += 0x1000;
    if (hasAudio) {
        audioOffset = size;
        size += 0x358;
    }
    u8 *next = (u8 *)func_0036EDAC(size, "demo stream buffer", __PRETTY_FUNCTION__);
    buffer = next;
    workspace[0] = next;
    workspace[1] = next + 0x800;
    u8 *data = next + 0x1000;
    for (s32 i = 0; i < capacity; i++)
        buffers[i] = data + info->blockSize * i;

    if (!hasAudio)
        return;
    if (!func_0035E788(func_0024CD04)) {
        hasAudio = false;
        return;
    }
    audioWork = (AudioWork *)(buffer + audioOffset);
    audioHeader = (AudioHeader *)(buffer + audioOffset + 0x2E0);
    AudioHeader *h = audioHeader;
    h->magic = 0x54535845;
    h->channels = info->channels << 16;
    h->rate = info->rate;
    h->loops = 0;
    h->loopStart = 0;
    h->loopEnd = info->audioSize / 0x800 + 0x28;
    for (s32 i = 0; i < 8; i++) {
        h->unk58[i] = 0;
        h->right[i] = 0;
        h->left[i] = 0;
    }
    h->right[1] = 0x407F;
    h->left[0] = 0x407F;
    func_003F6B88(audioWork, 0x38);
    s32 a, b, c, d;
    func_0035E75C(&a, &b, &c, &d);
    if (func_003F6EF8(audioWork, audioHeader, c, d, a, b)) {
        hasAudio = false;
        return;
    }
    func_003F7008(audioWork, this);
    func_003F7CC8(audioWork);
}
