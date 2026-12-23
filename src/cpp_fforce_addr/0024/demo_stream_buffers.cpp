/* matching device: -fforce-addr keeps the address of each table entry in a register. */
#include "demo_stream.h"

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
    header = 0;
    buffer = 0;
    duration = 0;
    time = 0;
    audioRequest = -1;
    request = -1;
    file = -1;
    bufferIndex = 0;
    unk54 = 0;
    D_006493C0++;
    volume = 1.0f;
    bufferCount = large ? 3 : 2;
    startPosition = 0x4000;
    block = 0;
    chunk = 0;
    processed = 0;
    reading = false;
    Mgr *files = &Mgr::instance();
    func_001DB074(files, &request, name, 1, 0x1B6);
    func_001DA880(files, request, 1, 0);
    s32 result;
    func_001DB6A4(files, request, &result);
    func_001DB798(files, request);
    if (result < 0)
        return false;
    file = result;
    state = STREAM_READING_HEADER;
    header = (DemoStreamHeader *)func_0036EDAC(0x800, "str header", __PRETTY_FUNCTION__);
    func_001DB31C(files, &request, file, header, 0x800, 0);
    return true;
}
#else
bool DemoStream::initialize(const char *name, bool large)
{
    if (state)
        return false;
    header = 0;
    map = 0;
    duration = 0;
    time = 0;
    scaledTime = 0;
    audioRequest = -1;
    request = -1;
    file = -1;
    transfer = -1;
    bufferIndex = 0;
    unk54 = 0;
    D_006493C0++;
    volume = 1.0f;
    bufferCount = large ? 3 : 2;
    startPosition = 0x4000;
    iopMap = 0;
    buffer = 0;
    block = 0;
    chunk = 0;
    processed = 0;
    reading = false;
    Mgr *files = &Mgr::instance();
    snprintf(path, sizeof(path), name);
    state = STREAM_READING_HEADER;
    header = (DemoStreamHeader *)func_0036EDAC(0x800, "str header", __PRETTY_FUNCTION__);
    map = func_0036EDAC(0x1000, "str map", __PRETTY_FUNCTION__);
    iopMap = sceSifAllocSysMemory(0, 0x1000, 0);
    func_001DACF8(files, &request, name, header, 0, 0x800, false);
    return true;
}
#endif

void DemoStream::allocateBuffer()
{
    if (buffer)
        return;

    s32 audioOffset = 0;
    s32 size = header->bufferSize * bufferCount;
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
    for (s32 i = 0; i < bufferCount; i++)
        buffers[i] = (DemoBuffer *)(data + header->bufferSize * i);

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
    h->channels = header->audioChannels << 16;
    h->rate = header->audioRate;
    h->loops = 0;
    h->loopStart = 0;
    h->loopEnd = header->audioSize / 0x800 + 0x28;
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
