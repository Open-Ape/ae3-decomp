// Adds a character to a text list, in the font of the given name; a full list (1000 characters) hands out one spare entry instead.
#ifdef VERSION_SCPS_15096
// The Japanese form of the function in src/m2c/001E/func_001E2750.c, which has no font name and leaves out characters it has no
// picture for. Field names are inferred from their use.
#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
} __attribute__((aligned(16)));

struct Font;

struct Entry {
    s32 type;    // 0x00
    s32 code;    // 0x04
    Font *font;  // 0x08
    s32 cell;    // 0x0C
    s32 unk10;
    s32 unk14;
    f32 width;   // 0x18
    f32 height;  // 0x1C
    f32 scaleX;  // 0x20
    f32 scaleY;  // 0x24
    s32 unk28;
    u8 unk2C[0xE];
    s8 unk3A;
    u8 unk3B[5];
};

struct EntryList {
    Entry *entries;
    u32 count;
};

extern "C" {
extern Entry D_JP_007164D0;
Font *func_001EC440(const String &name) throw();
void func_001E2664(Entry *entry, s32 r, s32 g, s32 b, s32 a, f32 scale) throw();
void func_001EB0D8(Font *font, Entry *entry) throw();
}

extern "C" Entry *func_001E2750(EntryList *self, s32 code, const char *fontName)
{
    if (self->count < 1000) {
        Entry *entry = &self->entries[self->count];
        entry->code = code;
        entry->type = 2;
        entry->unk3A = 0;
        String name(fontName);
        entry->font = func_001EC440(name);
        entry->unk10 = 0;
        entry->width = 16.0f;
        entry->height = 16.0f;
        entry->unk14 = 0;
        entry->unk28 = 0;
        func_001E2664(entry, 0x80, 0x80, 0x80, 0x80, 1.0f);
        entry->scaleY = 1.0f;
        entry->scaleX = 1.0f;
        entry->cell = 0;
        func_001EB0D8(entry->font, entry);
        self->count++;
        return entry;
    }
    String name(fontName);
    D_JP_007164D0.font = func_001EC440(name);
    return &D_JP_007164D0;
}
#endif
