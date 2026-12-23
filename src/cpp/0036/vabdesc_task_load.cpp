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
void *func_001DD6B0() throw(); /* the default allocator for files */
void func_001DD930(FileBuf *, const char *path, void *allocator, u8) throw(); /* reads a file */
void func_001DDB60(FileBuf *) throw();                                        /* releases it */
/* matching device: operator new under its address name, so that it cannot throw here. */
void *func_0041B800(u32 size) throw();
void func_00361AD4(Sound *) throw(); /* the constructor */
s32 func_0035FE34(Sound *) throw();
s32 func_00360040(Sound *, const u8 *source, void *iopBuffer, s32 size) throw(); /* sends data to the IOP */
s32 func_00360108(Sound *, s32 size, const char *name, s32) throw(); /* gets SPU memory; returns a handle */
s32 func_00368C3C(Cache *, const u8 *source, s32 size) throw();
s32 func_003704E8(s32 handle) throw();
s32 func_00369918(s32) throw(); /* the address of a block of SPU memory */
s32 func_003F6440(void *iopBuffer, s32 spuAddress, s32 size) throw(); /* starts a transfer; returns its number */
int func_003F64B8(s32 transfer) throw(); /* is it running? */
s32 func_00402E38(const u8 *header) throw(); /* opens a sound bank */
s32 func_00402F18(s32 bank, s32 spuAddress) throw(); /* tells it where its samples are */
s32 sceGsSyncV(s32) throw();
void *sceSifAllocIopHeap(s32) throw();
s32 sceSifFreeIopHeap(void *) throw();
u32 strlen(const char *) throw();
/* the string class of the C++ library */
void func_00626FB0(String *, const String *) throw();
String &func_00627600(String *, const char *, u32) throw();
void func_00627128(String *, const char *, const Alloc *) throw();
void func_00626D48(Rep *, Alloc *) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(String *) throw();
}

struct Sound { u8 unknown[0x34]; };

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    String(const String &s) { func_00626FB0(this, &s); }
    ~String() { Alloc a; func_00626D48((Rep *)p - 1, &a); func_00626C70(&a); func_00626C68(this); }
    const char *c_str() { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

static inline String operator+(const String &prefix, const char *suffix)
{
    String name(prefix);
    func_00627600(&name, suffix, strlen(suffix));
    return name;
}

static inline Sound *getSound()
{
    if (D_006B3EB0 == 0) {
        Sound *sound = (Sound *)func_0041B800(sizeof(Sound));
        func_00361AD4(sound);
        D_006B3EB0 = sound;
    }
    if (D_00697F10 == 0)
        func_0035FE34(D_006B3EB0);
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
    bank = func_00402E38(header);
    String name(D_00715418);
    memory = func_00360108(getSound(), size, name.c_str(), kind);
    if (cached) {
        func_00368C3C(D_006981D0, samples, size);
    } else if (samples != 0) {
        const u8 *source = samples;
        void *buffer = sceSifAllocIopHeap(PART);
        s32 left = size;
        s32 offset = 0;
        while (left > 0) {
            func_00360040(getSound(), source, buffer, PART);
            s32 part = left > PART ? PART : left;
            s32 transfer = func_003F6440(buffer, func_00369918(func_003704E8(memory)) + offset, part);
            while (func_003F64B8(transfer) != 0)
                sceGsSyncV(0);
            source += part;
            offset += part;
            left -= part;
        }
        sceSifFreeIopHeap(buffer);
    }
    func_00402F18(bank, func_00369918(func_003704E8(memory)));
    return bank;
}

s32 CVabdescTask::Load(const char *headerPath, const char *samplesPath, s32 kind)
{
    FileBuf *file = new FileBuf;
    func_001DD930(file, headerPath, func_001DD6B0(), 0);
    header = file;
    bank = func_00402E38(file->data);
    FileBuf *samples = new FileBuf;
    func_001DD930(samples, samplesPath, func_001DD6B0(), 0);
    u32 size = samples->size;
    String name = String(D_00715418) + samplesPath;
    memory = func_00360108(getSound(), size, name.c_str(), kind);

    void *buffer = sceSifAllocIopHeap(PART);
    const u8 *source = samples->data;
    u32 offset = 0;
    do {
        func_00360040(getSound(), source, buffer, PART);
        s32 transfer = func_003F6440(buffer, func_00369918(func_003704E8(memory)) + offset, PART);
        while (func_003F64B8(transfer) != 0)
            sceGsSyncV(0);
        offset += PART;
        source += PART;
    } while (offset < samples->size);
    sceSifFreeIopHeap(buffer);
    func_00402F18(bank, func_00369918(func_003704E8(memory)));
    func_001DDB60(samples);
    operator delete(samples);
    return bank;
}
