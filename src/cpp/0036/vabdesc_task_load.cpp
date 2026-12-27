// The two functions CVabdescTask::Load (name from the game's own debug text "CVabdescTask::Load():" at 0x00715418,
// which is also the start of the name of the SPU memory block): they open a sound bank and send its samples to SPU
// memory. The types of the arguments and the names of the members are inferred.
#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
struct FileBuf { const u8 *data; u32 size; void *allocator; };
struct Sound; /* the sound system */
struct Cache; /* sound data in IOP memory, see spu_cache.cpp */

extern "C" {
extern Sound *D_006B3EB0;
extern s32 D_00697F10;
extern Cache *D_006981D0;
extern const char D_0072BFB4;    /* '\0' */
extern const char D_00715418[]; /* "CVabdescTask::Load():" */
void *FileBuffer_getDefaultAllocator() throw(); /* the default allocator for files */
void FileBuffer_construct(FileBuf *, const char *path, void *allocator, u8) throw(); /* reads a file */
void FileBuffer_destruct(FileBuf *) throw();                                        /* releases it */
/* matching device: operator new under its address name, so that it cannot throw here. */
void *operator_new(u32 size) throw();
void Sound_construct(Sound *) throw(); /* the constructor */
s32 Sound_createState(Sound *) throw();
s32 Sound_sendToIop(Sound *, const u8 *source, void *iopBuffer, s32 size) throw(); /* sends data to the IOP */
s32 Sound_createSpuMem(Sound *, s32 size, const char *name, s32) throw(); /* gets SPU memory; returns a handle */
s32 SpuCache_loadAndWait(Cache *, const u8 *source, s32 size) throw();
s32 SHandle_h2p(s32 handle) throw();
s32 SpuMemTask_getAddress(s32) throw(); /* the address of a block of SPU memory */
s32 sg2_transferIopToSpu(void *iopBuffer, s32 spuAddress, s32 size) throw(); /* starts a transfer; returns its number */
int sg2_getTransferState(s32 transfer) throw(); /* is it running? */
s32 vab_open(const u8 *header) throw(); /* opens a sound bank */
s32 vab_setSpuAddress(s32 bank, s32 spuAddress) throw(); /* tells it where its samples are */
s32 sceGsSyncV(s32) throw();
void *sceSifAllocIopHeap(s32) throw();
s32 sceSifFreeIopHeap(void *) throw();
u32 strlen(const char *) throw();
/* the string class of the C++ library */
void string_constructCopy(String *, const String *) throw();
String &string_appendCharsN(String *, const char *, u32) throw();
void string_constructWithCString(String *, const char *, const Alloc *) throw();
void string_Rep_M_dispose(Rep *, Alloc *) throw();
void allocator_destruct_Char(Alloc *) throw();
void allocator_destruct_base_Char(String *) throw();
}

struct Sound { u8 unknown[0x34]; };

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    String(const String &s) { string_constructCopy(this, &s); }
    ~String() { Alloc a; string_Rep_M_dispose((Rep *)p - 1, &a); allocator_destruct_Char(&a); allocator_destruct_base_Char(this); }
    const char *c_str() { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

static inline String operator+(const String &prefix, const char *suffix)
{
    String name(prefix);
    string_appendCharsN(&name, suffix, strlen(suffix));
    return name;
}

static inline Sound *getSound()
{
    if (D_006B3EB0 == 0) {
        Sound *sound = (Sound *)operator_new(sizeof(Sound));
        Sound_construct(sound);
        D_006B3EB0 = sound;
    }
    if (D_00697F10 == 0)
        Sound_createState(D_006B3EB0);
    return D_006B3EB0;
}

class CVabdescTask {
public:
    s32 Load(const u8 *header, const u8 *samples, s32 size, s32 kind, bool cached);
    s32 Load(const char *headerPath, const char *samplesPath, s32 kind);

private:
    u8 pad00[0x14]; /* of the class for tasks */
    FileBuf *header; /* the file with the description of the bank, when it was read here */
    s32 bank;
    char *headerPath, *samplesPath; /* strings of the C++ library */
    s32 memory; /* handle of the SPU memory with the samples */
    const u8 *headerData; /* the description of the bank, when it belongs to somebody else */
};

enum { PART = 0x10000 };

s32 CVabdescTask::Load(const u8 *header, const u8 *samples, s32 size, s32 kind, bool cached)
{
    headerData = header;
    bank = vab_open(header);
    String name(D_00715418);
    memory = Sound_createSpuMem(getSound(), size, name.c_str(), kind);
    if (cached) {
        SpuCache_loadAndWait(D_006981D0, samples, size);
    } else if (samples != 0) {
        const u8 *source = samples;
        void *buffer = sceSifAllocIopHeap(PART);
        s32 left = size;
        s32 offset = 0;
        while (left > 0) {
            Sound_sendToIop(getSound(), source, buffer, PART);
            s32 part = left > PART ? PART : left;
            s32 transfer = sg2_transferIopToSpu(buffer, SpuMemTask_getAddress(SHandle_h2p(memory)) + offset, part);
            while (sg2_getTransferState(transfer) != 0)
                sceGsSyncV(0);
            source += part;
            offset += part;
            left -= part;
        }
        sceSifFreeIopHeap(buffer);
    }
    vab_setSpuAddress(bank, SpuMemTask_getAddress(SHandle_h2p(memory)));
    return bank;
}

s32 CVabdescTask::Load(const char *headerPath, const char *samplesPath, s32 kind)
{
    FileBuf *file = new FileBuf;
    FileBuffer_construct(file, headerPath, FileBuffer_getDefaultAllocator(), 0);
    header = file;
    bank = vab_open(file->data);
    FileBuf *samples = new FileBuf;
    FileBuffer_construct(samples, samplesPath, FileBuffer_getDefaultAllocator(), 0);
    u32 size = samples->size;
    String name = String(D_00715418) + samplesPath;
    memory = Sound_createSpuMem(getSound(), size, name.c_str(), kind);

    void *buffer = sceSifAllocIopHeap(PART);
    const u8 *source = samples->data;
    u32 offset = 0;
    do {
        Sound_sendToIop(getSound(), source, buffer, PART);
        s32 transfer = sg2_transferIopToSpu(buffer, SpuMemTask_getAddress(SHandle_h2p(memory)) + offset, PART);
        while (sg2_getTransferState(transfer) != 0)
            sceGsSyncV(0);
        offset += PART;
        source += PART;
    } while (offset < samples->size);
    sceSifFreeIopHeap(buffer);
    vab_setSpuAddress(bank, SpuMemTask_getAddress(SHandle_h2p(memory)));
    FileBuffer_destruct(samples);
    operator delete(samples);
    return bank;
}
