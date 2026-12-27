/* matching device: -fforce-addr. With it the addresses of some fields are calculated by themselves, as retail has it. */
#include "game/screen/subtitle.h"

typedef simd::Floats Floats;

extern "C" {
simd::Octaword Octaword_fromText(const char *text);

s32 text_create(const char *file, const simd::Octaword *key, const simd::Octaword &style);    /* makes a text, returns its handle */
void text_copy(const char *file, const simd::Octaword *key, char *out, s32 size);   /* the words of a text */
void text_listKeys(const char *file, TextKeyList *out);                 /* the names of all texts in a file */
u32 TextKeyList_getCount(TextKeyList *self);                                   /* how many they are */
void TextKeyList_get(simd::Octaword *out, TextKeyList *self, s32 index);
}

enum { SCREEN_HEIGHT = 448 };

/* The name of a text, or of a style in font_desc.exdb. */
union Name {
    char text[32];
    simd::Octaword name;
};

#ifdef VERSION_SCPS_15096
static inline bool isShown(const Credits *) { return true; }
#else
static const Name creditStyle = { "credit" };

static inline bool isShown(const Credits *self) { return self->isShown; }

/* Both halves are read before the first one is written. */
static inline void copyName(Name &out, const Name &other)
{
    u128 lo = other.name.lo, hi = other.name.hi;
    out.name.lo = lo;
    out.name.hi = hi;
}
#endif

/*
 * Every line begins at the lower edge of the screen and moves upwards. The roll ends when the last one has come up by its own
 * height: the text file must have enough empty lines at its end. A new line takes the handle of the one that began 22 lines before,
 * which has left the screen by then. If the time jumps over some lines, those are never made.
 */
extern "C" bool Credits_setTime(Credits *self, f32 time)
{
    if (self->name[0]) {
        if (time <= 0.0f)
            return false;
        if (!self->isCounted) {
            text_listKeys(self->name, &self->keys);
            self->height = self->lineHeight * (f32)TextKeyList_getCount(&self->keys);
            self->isCounted = true;
        }

        s32 line = (s32)((f32)TextKeyList_getCount(&self->keys) * time / self->duration);
        if (self->lastLine < line && line < (s32)TextKeyList_getCount(&self->keys) && isShown(self)) {
            char words[0x100];
            Name key, name;
            self->lastLine = line;
            TextKeyList_get(&key.name, &self->keys, line);
            text_copy(self->name, &key.name, words, sizeof(words));
            TextHandle &text = self->lines[self->lastLine % CREDITS_LINES];
            removeText(text);
            if (words[0]) {
#ifdef VERSION_SCPS_15096
                TextKeyList_get(&key.name, &self->keys, self->lastLine);
                text.id = text_create(self->name, &key.name, Octaword_fromText("default"));
#else
                copyName(key, creditStyle);
                TextKeyList_get(&name.name, &self->keys, self->lastLine);
                text.id = text_create(self->name, &name.name, key.name);
#endif
                TextLabel_allowMoving(labelOf(text));
                TextLabel_setStays(labelOf(text), 1);
                TextLabel_setInstant(labelOf(text), 1);
                TextLabel_setFadesIn(labelOf(text), 0);
                TextLabel_setScale(labelOf(text), self->letterSize);
#ifndef VERSION_SCPS_15096
                showText(text, self->isShown);
#endif
            }
        }

        if (line < (s32)TextKeyList_getCount(&self->keys)) {
            /* From the newest line upwards. */
            s32 index = self->lastLine % CREDITS_LINES;
            f32 y = self->lineHeight * self->lastLine - self->height * time / self->duration + (f32)SCREEN_HEIGHT;
            for (s32 i = 0; i < CREDITS_LINES; i++) {
                TextHandle &text = self->lines[index--];
                if (exists(text)) {
                    simd::Vector place = self->place;
                    Floats offset = (Floats)makeVector(0.0f, y * (1.0f / SCREEN_HEIGHT), 0.0f, 0.0f);
                    TextLabel_setScreenPlace(labelOf(text), (u128)__builtin_mips5900_vadd(15, place, offset, place));
                }
                y -= self->lineHeight;
                if (index < 0)
                    index = CREDITS_LINES - 1;
            }
            return true;
        }
    }
    return false;
}
