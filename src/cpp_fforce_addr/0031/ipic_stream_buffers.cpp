/* matching device: -fforce-addr keeps the address of each table entry in a register. */
/* A picture stream reads compressed pictures from a file and decodes them into textures. It can also play sound from
 * the same file. Names and layouts are inferred. */
#include "common.h"

struct AudioWork;
struct TexDb;
struct Texture;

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
    s32 width;
    s32 height;
    u8 unk1C[4];
    s32 frameSize;
    u8 unk24[0xC];
    s32 rate;
    s32 channels;
    u8 unk38[0xC];
    s32 audioSize;
};

struct IpicStream {
    u8 unk0[8];
    s32 state;
    s32 id0C;
    s32 id10;
    s32 id14;
    StreamInfo *info;
    u8 *buffer;
    AudioHeader *audioHeader;
    AudioWork *audioWork;
    u8 unk28[4];
    u8 *frames[2];
    s32 unk34;
    Texture **textures[2];
    s32 unk40;
    s32 *shown[2];
    s32 unk4C;
    s32 columns;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    bool hasAudio;
    u8 unk61;
    bool tiled;
    bool unk63;

    bool initialize(const char *, bool);
    void allocateBuffer();
};

extern "C" {
bool FileSystem_wait(Mgr *, s32, bool, s32);
#ifdef VERSION_SCPS_15096
bool FileSystem_openOnDisc(Mgr *, s32 *, const char *, s32, s32);
#else
bool FileSystem_openOnDisc(Mgr *, s32 *, const char *, s32, s32, s32, s32);
#endif
bool FileSystem_read(Mgr *, s32 *, s32, void *, s32, bool);
u8 FileSystem_getResult(Mgr *, s32, s32 *);
bool FileSystem_release(Mgr *, s32);
void MovieSystem_openIpuQueue(void);
TexDb *getTexDb(void);
Texture *TexDb_add(TexDb *, const char *, void *, s32);
void TexDb_uploadInStrips(TexDb *, Texture *);
s32 IpicStream_onAudioRequest(s32, u32, s32);
s32 tim2_getSize(s32, s32);
void tim2_writeHeader(void *, s32, s32);
void SoundStream_getBuffers(s32 *, s32 *, s32 *, s32 *);
s32 SoundStream_setCallback(s32 (*)(s32, u32, s32));
void *MemoryManager_allocate(s32 size, const char *file, const char *func);
void Sg2ExSt_clearWork(AudioWork *, s32);
s32 Sg2ExSt_open(AudioWork *, AudioHeader *, s32, s32, s32, s32);
s32 Sg2ExSt_setUserData(AudioWork *, void *);
s32 Sg2ExSt_startPreload(AudioWork *);
s32 snprintf(char *, u32, const char *, ...);
}

bool IpicStream::initialize(const char *name, bool tiled)
{
    s32 result;

    if (state)
        return false;
    this->tiled = tiled;
    id10 = -1;
    id0C = -1;
    id14 = -1;
    unk58 = 0;
    info = 0;
    buffer = 0;
    unk34 = 0;
    unk40 = 0;
    unk4C = 0;
    unk63 = false;
    MovieSystem_openIpuQueue();
    Mgr *files = &Mgr::instance();
#ifdef VERSION_SCPS_15096
    FileSystem_openOnDisc(files, &id0C, name, 1, 0666);
#else
    FileSystem_openOnDisc(files, &id0C, name, 1, 0666, 0, 0);
#endif
    FileSystem_wait(files, id0C, true, 0);
    FileSystem_getResult(files, id0C, &result);
    FileSystem_release(files, id0C);
    if (result < 0)
        return false;
    id14 = result;
    state = 1;
    info = (StreamInfo *)MemoryManager_allocate(0x800, "ipm header", __PRETTY_FUNCTION__);
    FileSystem_read(files, &id0C, id14, info, 0x800, false);
    return true;
}

void IpicStream::allocateBuffer()
{
    if (buffer)
        return;

    s32 audioOffset = 0;
    s32 blocks = info->width / 16;
    s32 columns = tiled ? blocks : 1;
    s32 textureSize = tim2_getSize(tiled ? 16 : info->width, info->height);
    s32 packets = blocks * 4 + textureSize * columns;
    s32 tables = info->frameSize + columns * 4;
    s32 size = (packets + tables) * 2;
    size = (size + 127) / 128 * 128;
    if (hasAudio) {
        audioOffset = size;
        size += 0x358;
    }
    u8 *next = (u8 *)MemoryManager_allocate(size, "ipic stream buffer", __PRETTY_FUNCTION__);
    buffer = next;
    for (s32 i = 0; i < columns * 2; i++) {
        tim2_writeHeader(next, tiled ? 16 : info->width, info->height);
        next += textureSize;
    }
    frames[0] = next;
    frames[1] = frames[0] + info->frameSize;
    textures[0] = (Texture **)(frames[0] + info->frameSize * 2);
    textures[1] = textures[0] + columns;
    shown[0] = (s32 *)(textures[1] + columns);
    shown[1] = shown[0] + blocks;

    TexDb *db = getTexDb();
    next = buffer;
    for (s32 i = 0; i < columns * 2; i++) {
        char label[32];
        snprintf(label, sizeof(label), "ipic_%08x", next);
        textures[0][i] = TexDb_add(db, label, next, 0);
        if (!tiled)
            TexDb_uploadInStrips(db, textures[0][i]);
        next += textureSize;
    }
    for (s32 i = 0; i < blocks; i++) {
        shown[0][i] = shown[1][i] = -1;
    }
    this->columns = columns;
    if (!hasAudio)
        return;
    if (!SoundStream_setCallback(IpicStream_onAudioRequest)) {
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
    h->loopEnd = info->audioSize / 0x800 + 1;
    for (s32 i = 0; i < 8; i++) {
        h->unk58[i] = 0;
        h->right[i] = 0;
        h->left[i] = 0;
    }
    h->right[1] = 0x407F;
    h->left[0] = 0x407F;
    Sg2ExSt_clearWork(audioWork, 0x38);
    s32 a, b, c, d;
    SoundStream_getBuffers(&a, &b, &c, &d);
    if (Sg2ExSt_open(audioWork, audioHeader, c, d, a, b)) {
        hasAudio = false;
        return;
    }
    Sg2ExSt_setUserData(audioWork, this);
    Sg2ExSt_startPreload(audioWork);
}
