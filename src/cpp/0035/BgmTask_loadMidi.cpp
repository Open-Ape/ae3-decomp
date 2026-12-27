#include "common.h"

struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { u32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));
struct Data {
    s32 handle;
    s32 pad[2];
    s32 value;
    s32 unk;
    s32 *file;
};
struct Self {
    u8 pad[0x14];
    Data *data;
};

extern "C" {
extern char D_00713D88[];
extern void *D_006B3EB0, *D_00697F10;
void string_constructWithCString(String *, const char *, Alloc *);
void string_Rep_M_dispose(Rep *, Alloc *);
void allocator_destruct_Char(Alloc *);
void allocator_destruct_base_Char(String *);
u32 string_findCharsN(String *, const char *, u32, u32);
void *_Znwj(unsigned int);
void Sound_construct(char **);
void Sound_createState(void *);
s32 Sound_loadVabFromFiles(void *, s32, s32, s32);
void **FileBuffer_getDefaultAllocator();
void FileBuffer_construct(s32 *, const char *, void **, s32);
s32 SHandle_h2p(s32);
int CVabdescTask_getVabId(char *);
s32 Sg2Sequence_open(s32, s32, s32);
void CTask_setSubname(Self *, const char *);
void BgmTask_doNothing(Self *);
}

static inline void dispose(String *s, Alloc *a) {
    string_Rep_M_dispose((Rep *)s->p - 1, a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(s);
}

/* Loads a piece of music from a single .mid file with the instruments of two given files; other names are ignored. */
extern "C" void BgmTask_loadMidi(Self *self, const char *name, s32 a, s32 b) {
    String str;
    Alloc alloc;
    String suffix;
    Alloc tmp;
    string_constructWithCString(&str, name, &alloc);
    string_constructWithCString(&suffix, D_00713D88, &alloc);
    s32 match = string_findCharsN(&str, suffix.p, 0, ((Rep *)suffix.p - 1)->len) == ((Rep *)str.p - 1)->len - 4;
    /* matching device: narrow the suffix comparison to a byte */
    asm("" : "+r"(match));
    match &= 0xFF;
    dispose(&suffix, &tmp);
    if (match) {
        Data *data = self->data;
        if (!D_006B3EB0) {
            void *p = _Znwj(0x34);
            Sound_construct((char **)p);
            D_006B3EB0 = p;
        }
        if (!D_00697F10)
            Sound_createState(D_006B3EB0);
        data->handle = Sound_loadVabFromFiles(D_006B3EB0, a, b, 1);
        Data *target = self->data;
        s32 *file = (s32 *)_Znwj(12);
        FileBuffer_construct(file, name, FileBuffer_getDefaultAllocator(), 0);
        target->file = file;
        Data *out = self->data;
        out->value = Sg2Sequence_open(CVabdescTask_getVabId((char *)SHandle_h2p(out->handle)), *self->data->file, 2);
        CTask_setSubname(self, name);
        BgmTask_doNothing(self);
    }
    dispose(&str, &tmp);
}
