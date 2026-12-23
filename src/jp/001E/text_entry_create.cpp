// Adds an empty sprite for a letter in the font of the given name. A full list (1000 sprites) hands out a spare one.
#ifdef VERSION_SCPS_15096
// The Japanese form of the function in src/m2c/001E/func_001E2750.c, which has no font name and leaves out letters that it
// has no picture for.
#include "text_letter.h"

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

// The sprites of a frame.
struct SpriteList {
    LetterSprite *sprites;
    u32 count;
};

extern "C" {
extern LetterSprite D_JP_007164D0;
Font *func_001EC440(const String &name) throw();
void func_001E2664(LetterSprite *sprite, s32 r, s32 g, s32 b, s32 a, f32 scale) throw();
void func_001EB0D8(Font *font, LetterSprite *sprite) throw();
}

extern "C" LetterSprite *func_001E2750(SpriteList *self, s32 code, const char *fontName)
{
    if (self->count < 1000) {
        LetterSprite *sprite = &self->sprites[self->count];
        sprite->code = code;
        sprite->effect = 2;
        sprite->centred = 0;
        String name(fontName);
        sprite->font = func_001EC440(name);
        sprite->x = 0;
        sprite->width = 16.0f;
        sprite->height = 16.0f;
        sprite->y = 0;
        sprite->z = 0;
        func_001E2664(sprite, 0x80, 0x80, 0x80, 0x80, 1.0f);
        sprite->scaleY = 1.0f;
        sprite->scaleX = 1.0f;
        sprite->field0C = 0;
        func_001EB0D8((Font *)sprite->font, sprite);
        self->count++;
        return sprite;
    }
    String name(fontName);
    D_JP_007164D0.font = func_001EC440(name);
    return &D_JP_007164D0;
}
#endif
