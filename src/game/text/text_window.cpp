/*
 * The codes of letters, and what is left of a test of fonts; include/game/text/text_window.h describes both.
 *
 * The functions with an address for a name are empty.
 */

#include "game/text/text_window.h"
#include "m2c_ee_packed.h"

/* Empties a vector of strings: erase of the library, from the first to the last one. The templates are needed: of plain
 * functions the compiler would leave some as calls. */
template <class T> inline T *copyDown(T *first, T *last, T *to)
{
    for (s32 count = last - first; count > 0; --count) {
        *to = *first;
        ++first;
        ++to;
    }
    return to;
}
template <class T> inline VectorPlace<T> copyDown(VectorPlace<T> first, VectorPlace<T> last, VectorPlace<T> to)
{
    return VectorPlace<T>(copyDown(first.base(), last.base(), to.base()));
}
template <class I> inline void callDestructors(I first, I last)
{
    for (; first != last; ++first)
        string_destruct(&*first);
}
struct StringVector : Vector<String> {
    iterator erase(iterator first, iterator last)
    {
        iterator place(copyDown(last, end(), first));
        callDestructors(place, end());
        this->last = this->last - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }
};
static inline void clearStrings(StringVector *strings) { strings->clear(); }

/* The debug letters (system/debug_menu_window): a pointer to where they are collected. */
struct DebugPrinter {
    u8 list;
};

/* A file in memory (files/file_buffer): here a text with 16 bits for a letter. */
struct TextInMemory {
    u16 *letters;
    u32 bytes;
    void *allocator;

    u32 size() const { return bytes >> 1; }
    static void *operator new(u32 size) { return _Znwj(size); }
    TextInMemory(const char *fileName, void *allocator, u8 isChecked);
};

/* A name as it stands in a source. */
union NameText {
    char text[32];
    simd::Octaword name;
};
#define NAME(letters) copyOf(({ static const NameText constant = {letters}; &constant; }))
static inline simd::Octaword copyOf(const NameText *constant) { return constant->name; }

struct TextLabel;
struct LetterSprite;

/* A picture with motions, as the menus have them (area screen). */
struct PictureData {
    u8 unknown_00[8];
    f32 length;                     /* of the motions, in frames */
};
struct Picture {
    PictureData *data;
    s32 unknown_04[6];

    static void *operator new(u32 size) { return _Znwj(size); }
    Picture()
    {
        data = 0;
        unknown_04[1] = 0;
        unknown_04[0] = 0;
        unknown_04[2] = 0;
        unknown_04[3] = 0;
        unknown_04[4] = 0;
    }
};
struct PictureFiles {
    static void *operator new(u32 size) { return _Znwj(size); }
};

/* A list of the keys of a text file. */
struct KeyList {
    void *keys;
} __attribute__((aligned(16)));

/* The buttons of the first controller. */
struct PadButtons {
    u32 held;
    u32 pressed;                    /* since the last frame */
};

/* One line of the table of textCode_findJis. */
struct JisPair {
    u16 unicode, jis;
};

extern "C" {
extern Vector<TextInMemory *> fontTest_texts;
extern StringVector fontTest_textFiles;
extern String fontTest_fileName;
extern const char fontTest_printedText[];
extern s32 fontTest_label;
extern u8 fontTest_fontSwitch, fontTest_labelSwitch;
extern s32 fontTest_labelState, fontTest_counter, fontTest_fontState, fontTest_pictureState, fontTest_squareX;
extern f32 fontTest_labelTime, fontTest_labelY, fontTest_pictureTime;
extern const char *fontTest_fonts[];
extern Picture *fontTest_picture;
extern PadButtons pads_states;
extern u8 menuKeys[];                     /* the buttons for menus */
extern f32 game_pictureTime;                      /* seconds since the last field */
extern PictureFiles *boss_cutinLoader;            /* all files with pictures */

DebugPrinter *debugText_get();                                  /* the debug letters */
void DebugText_setColor(DebugPrinter *, s32 color);
void DebugText_moveTo(DebugPrinter *, s32 x, s32 y);
void DebugText_setDepth(DebugPrinter *, s32 z);
void DebugText_print(DebugPrinter *, const char *format, ...);    /* printf */

void *FileBuffer_getDefaultAllocator() throw();                                  /* the allocator for files */
void FileBuffer_construct(TextInMemory *, const char *fileName, void *allocator, u8 isChecked) throw(); /* loads a file */
s32 textSystem_getFontCache() throw();                                    /* the fonts */
void FontCache_setAfterFrameSwitch(s32 fonts, s32) throw();
void FontCache_onTestButton(s32 fonts);                                  /* empty */
s32 fontFiles_loadMain(const char *font);                            /* takes a font for the texts */

#ifdef VERSION_SCPS_15096
LetterSprite *textSystem_addLetter(s32 code, MemberString *text);            /* a letter for this frame */
#else
LetterSprite *textSystem_addLetter(s32 code);
#endif
void LetterSprite_setPosition(LetterSprite *, f32 x, f32 y);               /* its place */
void LetterSprite_setSize(LetterSprite *, f32 width, f32 height);      /* its size */
void LetterSprite_setRgba(LetterSprite *, s32 red, s32 green, s32 blue, s32 alpha, f32 q); /* its color */

s32 SHandle_isAlive(s32 handle);                                  /* whether the object still exists */
TextLabel *SHandle_h2p(s32 handle);                           /* the object with this handle */
void CTask_kill(TextLabel *);
void TextLabel_setScreenPlace(TextLabel *, s128 place);                    /* its place, in parts of the screen */
/* let a factor for the color change in some seconds */
void TextLabel_fadeTint(TextLabel *, f32 red, f32 green, f32 blue, f32 alpha, f32 seconds, u32 number);
void TextLabel_fadeShade(TextLabel *, f32 red, f32 green, f32 blue, f32 alpha, f32 seconds, u32 number);
s32 MenuKeys_get(void *, s32);                                 /* which button for menus is pressed */
s32 sound_play(const simd::Octaword &sound);                 /* plays a sound */

void TextKeyList_construct(KeyList *);                                  /* its constructor */
void TextKeyList_walk(KeyList *);                                  /* goes through the list without effect */
void TextKeyList_destruct(KeyList *);                                  /* its destructor */
void text_listKeys(const char *file, KeyList *);                /* all keys of a text file */

void Layout_setFile(Picture *, s32 data);
void Layout_clear(Picture *);                                  /* deletes the picture */
void Layout_createSprites(Picture *, s32);
void Layout_setFlags(Picture *, s32);
s32 LayoutFinder_find(PictureFiles *, const char *file, const char *folder, const char *name); /* finds a picture */
/* the motions of a picture at a time, and drawing it */
void Layout_setPlaceFrame(Picture *, f32 time);
void Layout_setTextureFrame(Picture *, f32 time);
void Layout_setScaleFrame(Picture *, f32 time, f32, f32);
void Layout_setOpacityFrame(Picture *, f32 time);
void Layout_setOffset(Picture *, f32 x, f32 y);

s32 *getTexDb();                                           /* all textures */
s32 TexDb_findText(s32 *textures, const char *name);
u8 *TexDb_getPixels(s32 *textures, s32 number);                   /* the pixels of a texture */
s32 TexDb_getColors(s32 *textures, s32 number);

void vector_destroyPointers_String(String *first, String *last, s32) throw();   /* the ends of these strings */
void StringVector_free(String *first, s32 count) throw();           /* frees the memory of a vector */

void FontTestMessage_update(FontTestMessage *);
void FontTestMessages_destruct(Vector<FontTestMessage *> *);
void FontTestTexts_insert(Vector<TextInMemory *> *, VectorPlace<TextInMemory *>, TextInMemory *const &);
void FontTestTexts_free(TextInMemory **, s32 count);
void fontTest_onTextsLoaded() throw();
void fontTest_endConstruct() throw();
void fontTest_beforeUpdate();
void FontTest_beginConstruct(FontTest *) throw();
void FontTest_loadTexts(FontTest *) throw();
}

inline TextInMemory::TextInMemory(const char *fileName, void *allocator, u8 isChecked)
{
    FileBuffer_construct(this, fileName, allocator, isChecked);
}

typedef Vector<TextInMemory *> TextVector;
typedef VectorPlace<TextInMemory *> TextPlace;

/* Moves pointers to a place in front of them; returns the end of the copy. */
static inline TextInMemory **moveTexts(TextInMemory **first, TextInMemory **last, TextInMemory **to)
{
    memmove(to, first, sizeof(TextInMemory *) * (last - first));
    return to + (last - first);
}
static inline TextPlace moveTexts(TextPlace first, TextPlace last, TextPlace to)
{
    return TextPlace(moveTexts(first.base(), last.base(), to.base()));
}

/* The same for a place behind them; returns the begin of the copy. */
static inline TextPlace moveTextsUp(TextPlace first, TextPlace last, TextPlace toEnd)
{
    s32 count = last - first;
    memmove(toEnd.base() - count, first.base(), sizeof(TextInMemory *) * count);
    return TextPlace(toEnd.base() - count);
}

static inline void *getMemory(u32 size)
{
    void *memory = malloc(size);
    if (memory == 0)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}
static inline TextInMemory **allocateTexts(u32 count)
{
    return count == 0 ? 0 : (TextInMemory **)getMemory(count * sizeof(TextInMemory *));
}
static inline void freeTexts(TextInMemory **texts, u32 count) { if (count != 0) free(texts); }

/* Whether one of these buttons has just been pressed. */
static inline bool isPressed(u32 buttons) { return (pads_states.pressed & buttons) != 0; }
static inline bool isPressed1() { return isPressed(0x200) | isPressed(0x40) | isPressed(0x4); }
static inline bool isPressed2() { return isPressed(0x80) | isPressed(0x10); }
static inline bool isPressed3() { return isPressed(0x8) | isPressed(0x20) | isPressed(0x100); }
static inline s32 isAnyPressed() { return isPressed1() | isPressed2() | isPressed3(); }

extern "C" {

/* The codes of letters */

s32 textCode_jisToIndex(u16 jis)
{
    u32 row = jis >> 8;
    u32 cell = jis & 0xFF;
    if (row - 0x21 < 94 && cell >= 0x21 && cell < 0x7F)
        return (row * 94 + cell - (0x21 * 94 + 0x21)) & 0xFFFF;
    return 0;
}

#ifdef VERSION_SCPS_15096
/* This version has a table for all codes; 0xFFFF is not in it. */
extern u16 textCode_jisTable[];
s32 textCode_unicodeToJis(u16 code)
{
    if (code < 0xFFFF)
        return textCode_jisTable[code];
    return 0;
}
#else
extern JisPair textCode_jisTable[];         /* 6879 pairs in the order of Unicode */
u16 textCode_findJis(u16 code);
s32 textCode_unicodeToJis(u16 code) { return textCode_findJis(code); }
#endif

/* 0 for a letter that is not ASCII. No callers. */
s32 textCode_toAscii(s32 code)
{
    code &= 0xFFFF;
    return code >= 0x80u ? 0 : code & 0xFF;
}

/* The two letters whose codes mean something else in Japanese texts of one byte: the yen and a line above. No callers. */
s32 textCode_isBackslashOrTilde(u16 code)
{
    s32 result = 0;
    if (code == '\\' || code == '~')
        result = 1;
    return result;
}

/* The length of a letter is taken from its first byte. A letter of four bytes loses its upper part: it has no place in 16 bits. */
void textCode_fromUtf8(const u8 *from, s32 size, u16 *to, s32 capacity)
{
    s32 read = 0;
    s32 written = 0;
    while (read < size && written < capacity) {
        u8 lead = from[0];
        s32 more = 0;
        s32 code = 0;
        if ((lead & 0xF0) == 0xF0) {
            more = 3;
            code = ((from[3] & 0x7F) | ((from[2] & 0x7F) << 6 | (from[1] & 0x7F) << 12)) & 0xFFFF;
        } else if ((lead & 0xE0) == 0xE0) {
            more = 2;
            code = ((from[2] & 0x7F) | ((lead & 0x1F) << 12 | (from[1] & 0x7F) << 6)) & 0xFFFF;
        } else if ((lead & 0xC0) == 0xC0) {
            more = 1;
            code = (from[1] & 0x7F) | (lead & 0x3F) << 6;
        }
        from += more;
        if (more == 0)
            code = *from;
        *to++ = code;
        written += 2;
        read += more + 1;
        from++;
    }
    *to = 0;
}

#ifndef VERSION_SCPS_15096
u16 textCode_findJis(u16 code)
{
    s32 low = 0;
    u32 key = code;
    s32 high = 6879;
    do {
        s32 middle = (low + high) / 2;
        JisPair *pair = &textCode_jisTable[middle];
        if (key == pair->unicode)
            return pair->jis;
        if (key < pair->unicode)
            high = middle;
        else
            low = middle + 1;
    } while (low < high);
    return 0;
}
#endif

/* The test of fonts */

/* no callers */
void fontTest_printText()
{
    DebugPrinter printer = *debugText_get();
    DebugText_moveTo(&printer, 0, 200);
    DebugText_setDepth(&printer, -14);
    DebugText_setColor(&printer, 0x80000000);
    DebugText_print(&printer, "%s", fontTest_printedText);
}

/* Without effect: the place is set in a copy. No callers. */
void fontTest_setPrintPlace(s32 x, s32 y)
{
    DebugPrinter printer = *debugText_get();
    DebugText_moveTo(&printer, x, y);
}

/* Does nothing and is not called; probably left over from the test of the fonts. */
void fontTest_unusedEmpty() {}
/* Does nothing; called once when the test of the fonts has loaded its texts. */
void fontTest_onTextsLoaded() {}

static inline void addText(Vector<TextInMemory *> *texts, TextInMemory *const &text)
{
    if (texts->last != texts->limit) {
        makeCopy(texts->last, text);
        ++texts->last;
    } else {
        FontTestTexts_insert(texts, texts->end(), text);
    }
}

void FontTest_loadTexts(FontTest *)
{
    for (String *name = fontTest_textFiles.first; name != fontTest_textFiles.last; ++name) {
        TextInMemory *text = new TextInMemory(name->c_str(), FileBuffer_getDefaultAllocator(), 0);
        addText(&fontTest_texts, text);
    }
}

/* Does nothing; called once at the end of setting up the test of the fonts. */
void fontTest_endConstruct() {}

}

static inline void freeStrings(String *strings, u32 count) { StringVector_free(strings, count); }

/* The end of a local vector of strings. */
template <class T> inline void endStrings(T *first, T *last)
{
    for (; first != last; ++first)
        endStringInPlace(first);
}
/* matching device: this step more decides which end of the vector is read first. */
template <class T> inline void endAll(T *first, T *last) { endStrings(first, last); }

/* matching device: with a destructor in place of release the compiler would order the end of the function differently. */
struct LocalStrings : EmptyVector<String> {
    void release()
    {
        endAll(first, last);
        freeStrings(first, limit - first);
    }
};

extern "C" {

/* The list of file names is emptied before the texts are loaded, so there are none. */
void FontTest_construct(FontTest *self)
{
    FontTest_beginConstruct(self);
    self->messages = new EmptyVector<FontTestMessage *>;
    self->frame = 0;
    LocalStrings unused;
    FontCache_setAfterFrameSwitch(textSystem_getFontCache(), 1);
    clearStrings(&fontTest_textFiles);
    FontTest_loadTexts(self);
    fontTest_onTextsLoaded();
    fontTest_endConstruct();
    unused.release();
}

#ifdef VERSION_SCPS_15096
static inline LetterSprite *letterFor(s32 code, MemberString *text) { return textSystem_addLetter(code, text); }
#else
static inline LetterSprite *letterFor(s32 code, MemberString *) { return textSystem_addLetter(code); }
#endif

/* Draws all texts for each message, one below the other, and then deletes the first message that is done. */
void FontTest_drawMessages(FontTest *self)
{
    VectorPlace<FontTestMessage *> place;
    for (place = self->messages->begin(); place != self->messages->end(); place++) {
        FontTestMessage *message = *place;
        FontTestMessage_update(message);
        f32 y = message->y;
        for (VectorPlace<TextInMemory *> line = fontTest_texts.begin(); line != fontTest_texts.end(); ++line) {
            u16 *letters = (*line)->letters;
            f32 size = message->size;
            f32 x = message->x;
            for (u32 i = 0; i < (*line)->size(); i++) {
                LetterSprite *letter = letterFor(letters[i], &message->text);
                LetterSprite_setPosition(letter, x, y);
                LetterSprite_setSize(letter, size, size);
                LetterSprite_setRgba(letter, 128, 128, 128, message->opacity, 1.0f);
                x += size * 1.1f;
            }
            y += size * 1.1f;
        }
    }
    for (place = self->messages->begin(); place != self->messages->end(); place++) {
        FontTestMessage *message = *place;
        if (message->isDone) {
            Vector<FontTestMessage *> *messages = self->messages;
            if (place + 1 != messages->end())
                memmove(place.place, (place + 1).place, (char *)messages->last - (char *)(place + 1).place);
            --messages->last;
            delete message;
            break;
        }
    }
}

/* Lets both factors of the label's color go to the given ones. */
static inline void changeColor(s32 handle, f32 red, f32 green, f32 blue, f32 alpha, f32 seconds)
{
    /* matching device: the function has this much unused stack, probably of the original's messages. */
    char unused[0x130];
    TextLabel *label = SHandle_h2p(handle);
    TextLabel_fadeTint(label, red, green, blue, alpha, seconds, 2);
    TextLabel_fadeShade(label, red, green, blue, alpha, seconds, 2);
}

static inline void takeNextFont()
{
    fontFiles_loadMain(fontTest_fonts[fontTest_counter++]);
    if (fontTest_counter >= 3)
        fontTest_counter = 0;
}

/* Two tests. Nothing sets the switches, so both wait for ever. */
void fontTest_updateLabel()
{
    switch (fontTest_fontState) {
    case 0:
        if (fontTest_fontSwitch) {
            fontTest_fontState = 1;
            takeNextFont();
        }
        break;
    case 1:
        if (!fontTest_fontSwitch) {
            fontTest_fontState = 0;
            takeNextFont();
        }
        break;
    }
    switch (fontTest_labelState) {
    case 0:
        if (fontTest_labelSwitch)
            fontTest_labelState = 1;
        break;
    case 1: {
        /* This loop has no end: with the switch on, the program would stop here. */
        fontTest_counter++;
        f32 time = 0.0f;
        f32 done = time;
        for (;;) {
            time += game_pictureTime;
            s32 steps = 0;
            while (done < time) {
                if (++steps >= 11)
                    break;
                done += 0.003333332716f;
            }
            done = time;
        }
    }
    case 2:
        /* The label moves up; a button plays a sound. */
        fontTest_labelY -= 0.005f;
        fontTest_labelTime += game_pictureTime;
        fontTest_counter++;
        if (fontTest_labelY < 0.1f)
            fontTest_labelY = 0.1f;
        TextLabel_setScreenPlace(SHandle_h2p(fontTest_label), m2c_ee_vec4_bits(0.2f, fontTest_labelY, 1.0f, 1.0f));
        if (MenuKeys_get(menuKeys, 0) == 4) {
            simd::Octaword sound = NAME("p7_1");
            sound_play(sound);
        }
        break;
    case 3:
        if (MenuKeys_get(menuKeys, 0) == 4) {
            changeColor(fontTest_label, 1.0f, 1.0f, 1.0f, 1.0f, 0.3f);
            fontTest_labelState = 2;
        }
        break;
    }
    if (fontTest_labelState != 0 && !fontTest_labelSwitch) {
        if ((u8)SHandle_isAlive(fontTest_label))
            CTask_kill(SHandle_h2p(fontTest_label));
        fontTest_labelState = 1;
    }
}

/* A test of the picture that marks the end of a page. No callers. */
void fontTest_updatePicture()
{
    switch (fontTest_pictureState) {
    case 0:
        if (fontTest_labelSwitch) {
            fontTest_pictureState = 1;
            KeyList keys;
            TextKeyList_construct(&keys);
            text_listKeys("monitor", &keys);
            TextKeyList_walk(&keys);
            TextKeyList_destruct(&keys);
        }
        break;
    case 1: {
        Picture *picture = new Picture;
        fontTest_picture = picture;
        if (boss_cutinLoader == 0)
            boss_cutinLoader = new PictureFiles;
        Layout_setFile(picture, LayoutFinder_find(boss_cutinLoader, "ui_nextpage", "/static", "ui_static"));
        Layout_createSprites(picture, 8);
        Layout_setFlags(fontTest_picture, 4);
        fontTest_pictureState = 2;
        fontTest_pictureTime = 0.0f;
        break;
    }
    case 2:
        fontTest_pictureTime += 1.0f;
        if (fontTest_pictureTime >= fontTest_picture->data->length)
            fontTest_pictureTime -= fontTest_picture->data->length;
        Layout_setPlaceFrame(fontTest_picture, fontTest_pictureTime);
        Layout_setTextureFrame(fontTest_picture, fontTest_pictureTime);
        Layout_setScaleFrame(fontTest_picture, fontTest_pictureTime, 1.0f, 1.0f);
        Layout_setOpacityFrame(fontTest_picture, fontTest_pictureTime);
        Layout_setOffset(fontTest_picture, -0.3f, -0.3f);
        break;
    }
    if (fontTest_pictureState != 0 && !fontTest_labelSwitch) {
        if (fontTest_picture) {
            Layout_clear(fontTest_picture);
            fontTest_picture = 0;
        }
        fontTest_pictureState = 1;
    }
}

/* Does nothing; called once per frame before the test of the fonts updates its label. */
void fontTest_beforeUpdate() {}

void FontTest_update(FontTest *self)
{
    fontTest_beforeUpdate();
    fontTest_updateLabel();
    ++self->frame;
    if (isPressed(0x200))
        FontCache_onTestButton(textSystem_getFontCache());
}

/* Erases a square of 100 x 100 pixels in the texture "test", one pixel further to the right each time. No callers. */
void fontTest_eraseSquare()
{
    s32 number = TexDb_findText(getTexDb(), "test");
    u8 *row = TexDb_getPixels(getTexDb(), number);
    TexDb_getColors(getTexDb(), number);
    s32 before = fontTest_squareX;
    row += 100 * 512;
    fontTest_squareX = before + 1;
    s32 left = before + 101;
    for (s32 y = 0; y < 100; y++) {
        for (s32 x = left; x < left + 100; x++)
            row[x] = 0;
        row += 512;
    }
}

/* The drawing of the test of the fonts, which is empty; called once per frame when the texts are drawn. */
/* the part of drawing; empty */
void FontTest_draw(FontTest *) {}

void FontTest_destruct(FontTest *self)
{
    Vector<FontTestMessage *> *messages = self->messages;
    if (messages) {
        FontTestMessages_destruct(messages);
        _ZdlPv(messages);
    }
}

/* Does nothing; called once at the start of setting up the test of the fonts. */
void FontTest_beginConstruct(FontTest *) {}

/* The global objects of the file. In the original the compiler makes this function and the two after it. */
void fontTest_initStatics(s32 isBegin, s32 priority)
{
    /* matching device: the place of three allocators, of which one is used. */
    char allocators[0x30] __attribute__((aligned(16)));
    s32 difference = priority ^ 0xFFFF;
    if ((difference | (isBegin ^ 1)) == 0) {
        string_constructWithCString(&fontTest_fileName, "testdata/font/test.tm2", allocators);
        fontTest_textFiles.last = 0;
        fontTest_texts.first = 0;
        fontTest_texts.last = 0;
        fontTest_texts.limit = 0;
        fontTest_textFiles.first = 0;
        fontTest_textFiles.limit = 0;
        fontTest_label = 0;
    }
    if ((difference | isBegin) == 0) {
        FontTestTexts_free(fontTest_texts.first, fontTest_texts.limit - fontTest_texts.first);
        vector_destroyPointers_String(fontTest_textFiles.first, fontTest_textFiles.last, 0);
        StringVector_free(fontTest_textFiles.first, fontTest_textFiles.limit - fontTest_textFiles.first);
        string_Rep_M_dispose(fontTest_fileName.memory(), allocators);
        allocator_destruct_Char(allocators);
        allocator_destruct_base_Char(&fontTest_fileName);
    }
}

void fontTest_runInitStatics() { fontTest_initStatics(1, 0xFFFF); }
void fontTest_destroyStatics() { fontTest_initStatics(0, 0xFFFF); }

/* Inline functions of the file */

void FontTestTexts_insert(TextVector *self, TextPlace place, TextInMemory *const &text)
{
    if (self->last != self->limit) {
        makeCopy(self->last, *(self->last - 1));
        ++self->last;
        TextInMemory *copy = text;
        moveTextsUp(place, TextPlace(self->last - 2), TextPlace(self->last - 1));
        *place.base() = copy;
    } else {
        const u32 oldSize = self->size();
        const u32 size = oldSize != 0 ? 2 * oldSize : 1;
        TextPlace first(allocateTexts(size));
        TextPlace last(first);
        last = moveTexts(TextPlace(self->first), place, first);
        makeCopy(last.base(), text);
        ++last;
        last = moveTexts(place, TextPlace(self->last), last);
        freeTexts(self->first, self->limit - self->first);
        self->first = first.base();
        self->last = last.base();
        self->limit = first.base() + size;
    }
}

/* Waits for a button, 300 frames at most, then lets the letters shrink until they are gone. */
void FontTestMessage_update(FontTestMessage *self)
{
    switch (self->state) {
    case 0: {
        s32 pressed = isAnyPressed();
        bool waits = self->frame++ <= 300;
        bool leaves = true;
        if (waits) {
            leaves = false;
            if (pressed)
                leaves = true;
        }
        if (leaves)
            self->state = 1;
        break;
    }
    case 1:
        self->size -= self->size * 0.14285713f;
        if (self->size < 0.01f) {
            self->isDone = true;
            self->state = 2;
        }
        break;
    }
    self->opacity += self->opacity < 128;
}

void FontTestMessages_destruct(Vector<FontTestMessage *> *self)
{
    FontTestMessage **first = self->first;
    if (self->limit - first != 0)
        free(first);
}

void FontTestTexts_free(TextInMemory **texts, s32 count)
{
    if (count != 0)
        free(texts);
}

}
