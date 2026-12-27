/*
 * The texts on the screen (original name fntpkt.cc; the messages of its memory requests give line numbers up to 2064).
 *
 * A text is a label (TextLabel), a task in the tree of texts. In each frame it takes one or more steps: it begins the next
 * command of its text, or makes the next letters. Each letter is a task of its own (CSpr) below the label, which grows, blinks
 * and fades by itself and puts a picture (LetterSprite) into the list of the frame (FrontFntPkt); text_files draws the list.
 *
 * The texts come from files (TextFile) that are entered in the tree under "RichDocument/BinStaticData". include/game/text/
 * fntpkt.h has the functions that the menus use, fntpkt_types.h the classes.
 */

#include "game/text/fntpkt.h"
#include "game/text/font.h"
#include "game/text/library.h"
#include "name_compare.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Doublewords __attribute__((vector_size(16)));

/* The constant register of the VU0: (0, 0, 0, 1). */
register TextVector zeroVector asm("vf0");

/* matching device: a local object with an empty destructor, which makes the compiler keep a larger stack frame. */
struct KeepsFrame { ~KeepsFrame() {} };

extern "C" {
extern const void *TextLabel_vtable[], *TextFile_vtable[], *TextDocument_vtable[], *CSpr_vtable[];
extern f32 game_pictureTime;                          /* seconds since the last field */
extern s32 game_tvSystem;                          /* 1: a European screen with 512 lines */
extern s32 language_current;                          /* the language; 14 replaces the hyphen */
extern const s32 pictureHeight;                    /* the height of the screen */
extern u8 menuKeys[];                         /* the menu buttons */
extern f32 textEntranceRatio;
extern s32 textUtf8Count, textWideCount;
extern s32 D_0063F910;                          /* the last argument of text_addFile; nothing reads it */

s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
unsigned long gs_packRgbaq(s32 red, s32 green, s32 blue, s32 alpha, f32 q); /* packs a color */
void Octaword_fromText(TextName *out, const char *text);

/* memory for texts, with a note for the list of all requests */
void *textMemory_allocateCleared(s32 size, const char *note);        /* cleared */
void *textMemory_allocate(s32 size, const char *note);
void textMemory_free(void *memory, const char *note);     /* frees it */
s32 MemoryManager_allocate(s32 size, const char *name, const char *place);
void MemoryManager_free(LetterSprite *memory);

/* handles and the tree of tasks (rich_text.h) */
void *SHandle_h2p(s32 handle);                        /* the object of a handle */
s32 SHandle_isAlive(s32 handle);                          /* does it exist? */
void SHandle_trace(s32 handle, const char *text);       /* empty */
s32 SHandle_none();                                    /* the handle that means none */
s32 tasks_getRoot();                                    /* the root */
void CTask_construct_base(void *self, s32 parent);             /* constructor of a task */
void CTask_destruct_base(void *self);                         /* its destructor */
s32 CTask_AddTask(void *self, void *task);              /* adds a task below another one */
s32 CTask_getFolder(void *self, const char *name);        /* the task of this name below it; makes an empty one if there is none */
s32 CTask_findChild(void *self, const char *name);        /* the same, but none if there is none */
s32 CTask_findPathString(void *self, const String &path);      /* a task by its path */
void CTask_pause(void *self);                         /* pauses it */
void CTask_setName(void *self, const char *name);
void CTask_setSubname(void *self, const char *subname);
void CTask_kill(void *self);                         /* removes it and all below it */

const char *string_c_str(const String *);               /* c_str */
char *strcpy(char *, const char *);

/* fonts, tags and commands */
u8 *fontFiles_getMainName();                                    /* the name of the font */
void *fonts_findForLetter(s32 code);                          /* the font that has a letter */
void Font_onSymbolAdded(void *font, s32 code);
s32 Font_addLetter(void *font, LetterSprite *sprite);
f32 Font_getLetterGap(void *font);                          /* the space between two letters */
s32 characterSets_getRegion();
s32 fontColors_fromPlainColor(s32 color);                           /* a color of a text file as one of a letter */
void *buttonPicture_get();                                  /* the handler of the tags for pictures of buttons */
void textCode_fromUtf8(const char *text, s32 length, u16 *out, s32 size); /* UTF-8 to 16 bits for a letter */
void tags_clearBusy();                                   /* resets all handlers of tags */
s32 tags_onTextEnd(const TextName &name);                /* tells them that a text ends */
void CRichTextElement_construct(TextCommand *self, s32 type);        /* constructor of a command */
void CRichTextElement_setColor(TextCommand *self, Color color);
void CRichTextElement_destruct(TextCommand *self);                  /* destructor */
}

/* The object of a handle. */
static inline CSpr *letterOf(s32 handle) { return (CSpr *)SHandle_h2p(handle); }
static inline TextFile *fileOf(s32 handle) { return (TextFile *)SHandle_h2p(handle); }
static inline TextLabel *labelOf(s32 handle) { return (TextLabel *)SHandle_h2p(handle); }

/* Four numbers as a vector. */
static inline s128 vectorOf(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The first and the second number of a vector. */
static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: the low word of a register as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }

/* The original has the text "top level" in front of its first number: that is what __PRETTY_FUNCTION__ gives outside of a
 * function, probably in a default argument for finding lost memory. Without it the numbers have other addresses. */
struct MemoryNote {
    static void write(const char *place = __PRETTY_FUNCTION__);
};

/* A name as a constant: its letters, filled up with zeros. nameOf gives it as the two quadwords that are compared. */
struct NameText { char text[32]; } __attribute__((aligned(16)));
static inline const TextName &nameOf(const NameText &constant) { return *(const TextName *)&constant; }

/* The iterator of a vector of the C++ library. */
template <class T>
struct Place {
    T *item;

    Place() : item(0) {}
    explicit Place(T *const &item) : item(item) {}
    T *const &base() const { return item; }
    T &operator*() const { return *item; }
    Place &operator++() { ++item; return *this; }
    Place operator+(const s32 &n) const { return Place(item + n); }
};
template <class T> inline bool operator!=(const Place<T> &a, const Place<T> &b) { return a.base() != b.base(); }
template <class T> inline s32 operator-(const Place<T> &a, const Place<T> &b) { return a.base() - b.base(); }

/* The same, compared by value. */
template <class T>
struct PlainPlace {
    T *item;

    T &operator*() const { return *item; }
    PlainPlace &operator++() { ++item; return *this; }
};
template <class T> inline bool operator!=(const PlainPlace<T> &a, const PlainPlace<T> &b) { return a.item != b.item; }

struct DeleteAll {};

/* A string that a function makes for itself.
 * matching device: unlike String it does not destroy the allocator that its constructor gets, and it takes 16 bytes. */
struct NoAllocator { NoAllocator() {} char unused; } __attribute__((aligned(16)));
struct TextString {
    char *letters;

    TextString() {}
    void create(const char *text, const NoAllocator &a) { string_constructWithCString((String *)this, text, &a); }
    TextString(const char *text, const NoAllocator &a = NoAllocator()) { string_constructWithCString((String *)this, text, &a); }
    ~TextString()
    {
        NoAllocator a;
        string_Rep_M_dispose((StringMemory *)letters - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    operator const String &() const { return *(const String *)this; }
} __attribute__((aligned(16)));

/* The same for the first copy of the constructor of labels: there the compiler put _M_dispose in line for the first string.
 * matching device: both strings must have one type, so that they share their place on the stack. */
static inline s32 exchangeAndAdd(s32 *value, s32 n) { s32 old = *value; *value += n; return old; }
struct BareString {
    char *letters;

    StringMemory *memory() { return (StringMemory *)letters - 1; }
    void create(const char *text, const NoAllocator &a) { string_constructWithCString((String *)this, text, &a); }
    void destroy()
    {
        NoAllocator a;
        string_Rep_M_dispose(memory(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    void destroyInline()
    {
        StringMemory *shared = memory();
        NoAllocator a;
        if (exchangeAndAdd(&shared->otherUsers, -1) <= 0)
            string_Rep_M_destroy(shared, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    operator const String &() const { return *(const String *)this; }
} __attribute__((aligned(16)));

/* The letters of a string with a 0 behind them (c_str in line). */
static inline void assignLetter(char &to, const char &from) { to = from; }
static inline const char *endedText(String *s)
{
    u32 length = s->memory()->length;
    assignLetter(s->letters[length], D_0072BFB4);
    return s->letters;
}

/* Empties a list: erases the range from the first to the last item, which leaves nothing to move. */
template <class Item>
static inline void clearList(Item **&first, Item **&last)
{
    Item **begin = first, **end = last;
    memmove(begin, end, 0);
    s32 count = end - begin;
    last -= count;
}
#define CLEAR(list) clearList(list.first, list.last)

/* The lists of this file, at its end. */
struct LetterWidths;
extern "C" {
Place<s32> HandleList_erase(HandleList *self, Place<s32> first, Place<s32> last);
s32 *HandleList_copy(s32 *first, s32 *last, s32 *out, s32 category);
void HandleList_destroy(Place<s32> first, Place<s32> last, s32 category);
void HandleList_destroyAll(s32 *first, s32 *last, s32 category);
void HandleList_insert(HandleList *self, Place<s32> place, const s32 &handle);
void HandleList_push(HandleList *self, const s32 &handle);
void HandleList_free(s32 *first, s32 count);
void HandleList_destruct(HandleList *self);
DeleteAll TintList_deleteAll(PlainPlace<TextTint *> first, PlainPlace<TextTint *> last, DeleteAll action);
void TintList_free(TextTint **first, s32 count);
DeleteAll CommandList_deleteAll(PlainPlace<TextCommand *> first, PlainPlace<TextCommand *> last, DeleteAll action) throw();
void CommandList_free(TextCommand **first, s32 count);
void LettersList_free(u16 **first, s32 count);
void LetterWidths_clear(LetterWidths *self);
void LetterWidths_freeHeader(LetterWidths *self);
}

extern "C" {

/* --- The one who speaks -------------------------------------------------------------------------------------------------- */

/* What the tags <3dc word> and <face word> are handed to. There is one such object (textTagHandler); the tutorial
 * (tutorial_controller) puts its own there. */
struct TextFaceListener {
    virtual void on3dc(TextName word);
    virtual void onFace(TextName word);
};
extern TextFaceListener *textTagHandler;

/* matching device: the word is copied twice, first in the parentheses. */
void TextFaceListener_on3dc(TextFaceListener *self, const TextName &word)
{
    self->on3dc(({ TextName copy = word; copy; }));
}

void TextFaceListener_onFace(TextFaceListener *self, const TextName &word)
{
    self->onFace(({ TextName copy = word; copy; }));
}

/* --- Colors that change --------------------------------------------------------------------------------------------------- */

#ifdef VERSION_SCPS_15096
void TextTint_finishFade(TextTint *self);          /* sets the target color and ends the change */
#endif

/* Moves the color on by the time step; it goes evenly from the start to the target. */
void TextTint_update(TextTint *self)
{
    TintState *state = self->state;
    if (!state->isChanging)
        return;
    f32 time = state->time + game_pictureTime;
    state->time = time;
#ifdef VERSION_SCPS_15096
    if (state->duration != 0.0f) {
        f32 part = time / state->duration;
        TextVector from = __builtin_mips5900_vmulf(15, *(TextVector *)&state->start, 1.0f - part, from);
        TextVector to = __builtin_mips5900_vmulf(15, *(TextVector *)&state->target, part, to);
        *(TextVector *)&state->color = __builtin_mips5900_vadd(15, from, to, from);
        if (!(state->duration <= time))
            return;
    }
    TextTint_finishFade(self);
    /* matching device: keep the finish call before the epilogue. */
    asm volatile("" ::: "memory");
#else
    if (state->duration == 0.0f) {
        *(TextVector *)&state->color = *(TextVector *)&state->target;
        state->isChanging = false;
        return;
    }
    f32 part = time / state->duration;
    TextVector target = *(TextVector *)&state->target;
    TextVector from = __builtin_mips5900_vmulf(15, *(TextVector *)&state->start, 1.0f - part, from);
    TextVector to = __builtin_mips5900_vmulf(15, *(TextVector *)&state->target, part, to);
    *(TextVector *)&state->color = __builtin_mips5900_vadd(15, from, to, from);
    if (state->duration <= time) {
        *(TextVector *)&state->color = target;
        state->isChanging = false;
    }
#endif
}

s128 TextTint_getColor(TextTint *self)
{
    return self->state->color;
}

/* Lets the color change to another one in so many seconds; 0: in the next frame. */
void TextTint_fadeTo(TextTint *self, u128 color, f32 seconds)
{
    TintState *state = self->state;
    state->isChanging = true;
    state->start = TextTint_getColor(self);
    self->state->duration = seconds;
    *(u128 *)&self->state->target = color;
    *(s32 *)&self->state->time = 0;
}

/* The constructor, twice: the color is white and does not change. */
void TextTint_construct_base(TextTint *self)
{
    TintState *state = (TintState *)_Znwj(sizeof(TintState));
    s128 ones = m2c_ee_ppacw_bits(1.0f, 1.0f);
    state->color = m2c_ee_ppacw(ones, ones);
    s128 target = simd_Vector_make(1.0f, 1.0f, 1.0f, 1.0f);
    state->time = 0.0f;
    state->target = target;
    f32 zero = state->time;
    *(s8 *)&state->isChanging = 0;
    s128 start = simd_Vector_make(zero, zero, zero, zero);
    self->state = state;
    state->duration = 1.0f;
    state->start = start;
}

void TextTint_construct(TextTint *self)
{
    f32 one = 1.0f;
    TintState *state = (TintState *)_Znwj(sizeof(TintState));
    state->color = simd_Vector_make(one, one, one, one);
    state->target = simd_Vector_make(one, one, one, one);
    state->isChanging = false;
    state->time = 0.0f;
    state->start = simd_Vector_make(state->time, state->time, state->time, state->time);
    state->duration = one;
    self->state = state;
}

void TextTint_destruct_base(TextTint *self)
{
    if (self->state)
        _ZdlPv(self->state);
}

void TextTint_destruct(TextTint *self)
{
    if (self->state)
        _ZdlPv(self->state);
}

/* --- The pictures of the letters ------------------------------------------------------------------------------------------ */

void LetterSprite_setPosition(LetterSprite *self, f32 x, f32 y)
{
    self->x = x;
    self->y = y;
}

void LetterSprite_setRgba(LetterSprite *self, s32 red, s32 green, s32 blue, s32 alpha, f32 q)
{
    self->color = gs_packRgbaq(red, green, blue, alpha, q);
}

void LetterSprite_setColor(LetterSprite *self, Color color)
{
    self->color = color;
}

void LetterSprite_setSize(LetterSprite *self, f32 width, f32 height)
{
    self->width = width;
    self->height = height;
}

void LetterSprite_setScale(LetterSprite *self, f32 x, f32 y)
{
    self->scaleX = x;
    self->scaleY = y;
}

void LetterSprite_setZ(LetterSprite *self, s32 z)
{
    self->z = z;
}

void LetterSprite_setMode(LetterSprite *self, s32 mode)
{
    self->mode = mode;
}

}

/* Gets the memory for the pictures of all letters of a frame. */
void FrontFntPkt::OnInit()
{
    sprites = (LetterSprite *)MemoryManager_allocate(1000 * sizeof(LetterSprite), "FntPktBuff", __PRETTY_FUNCTION__);
    FrontFntPkt_clear(this);
}

extern "C" {

void FrontFntPkt_onExit(FrontFntPkt *self)
{
    MemoryManager_free(self->sprites);
    self->sprites = 0;
}

/* Empties the list at the beginning of a frame. */
void FrontFntPkt_clear(FrontFntPkt *self)
{
    self->count = 0;
}

void FrontFntPkt_afterFrame(FrontFntPkt *self)
{
}

/* Is it one of the four pictures of buttons (0xFFEB to 0xFFEE), which are no letters of a font? */
static inline u8 isPicture(s32 code) { return (u32)code - 0xFFEB < 4; }

/* Adds the picture of a letter, 16 x 16 pixels and grey (128 is the full brightness). Returns 0 if the list is full or no
 * font has the letter. The Japanese version gets the name of the font and gives a spare picture if the list is full. */
#ifdef VERSION_SCPS_15096
extern LetterSprite D_JP_007164D0;              /* the spare picture */
void *fontByName(const String &name) asm("fonts_findForLetter");

LetterSprite *FrontFntPkt_addLetter(FrontFntPkt *self, s32 code, const char *fontName)
{
    if (self->count < 1000) {
        LetterSprite *sprite = &self->sprites[self->count];
        sprite->code = code;
        sprite->effect = 2;
        sprite->centred = 0;
        TextString name(fontName);
        sprite->font = fontByName(name);
        sprite->x = 0;
        sprite->width = 16.0f;
        sprite->height = 16.0f;
        sprite->y = 0;
        sprite->z = 0;
        LetterSprite_setRgba(sprite, 128, 128, 128, 128, 1.0f);
        sprite->scaleY = 1.0f;
        sprite->scaleX = 1.0f;
        sprite->cell = 0;
        Font_addLetter(sprite->font, sprite);
        self->count++;
        return sprite;
    }
    TextString name(fontName);
    D_JP_007164D0.font = fontByName(name);
    return &D_JP_007164D0;
}
#else
LetterSprite *FrontFntPkt_addLetter(FrontFntPkt *self, s32 id)
{
    s32 code = id & 0xFFFF;
    void *found = fonts_findForLetter(code);
    void *font = found;
    if (found) {
        if ((u32)(id - 0x2000) < 0x10FF)
            Font_onSymbolAdded(found, id);
    } else {
        buttonPicture_get();
        if (isPicture(code))
            font = fonts_findForLetter(' ');
    }
    u32 count = self->count;
    LetterSprite *result = 0;
    if (count < 1000 && font) {
        LetterSprite *sprite = &self->sprites[count];
        sprite->width = 16.0f;
        sprite->effect = 2;
        sprite->code = id;
        sprite->font = font;
        sprite->centred = 0;
        sprite->x = 0;
        sprite->height = 16.0f;
        sprite->y = 0;
        sprite->z = 0;
        LetterSprite_setRgba(sprite, 128, 128, 128, 128, 1.0f);
        sprite->scaleY = 1.0f;
        sprite->cell = 0;
        sprite->scaleX = 1.0f;
        Font_addLetter(sprite->font, sprite);
        result = sprite;
        self->count = self->count + 1;
    }
    return result;
}
#endif

}

/* --- Documents ------------------------------------------------------------------------------------------------------------ */

/* A text as a list of parts. The labels can still show one (TEXT_FROM_DOCUMENT), but nothing makes one any more. */

extern "C" {
DeleteAll DocumentParts_deleteAll(Place<CommandList *> first, Place<CommandList *> last, DeleteAll);
void DocumentParts_construct(DocumentParts *self, const void *allocator);
void DocumentParts_free(DocumentParts *self);

void TextDocument_construct_base(TextDocument *self)
{
    u8 allocator[16];
    CTask_construct_base(self, SHandle_none());
    self->table = TextDocument_vtable;
    DocumentParts *parts = (DocumentParts *)_Znwj(sizeof(DocumentParts));
    parts->first = 0;
    parts->last = 0;
    parts->limit = 0;
    self->parts = parts;
}

void TextDocument_construct(TextDocument *self)
{
    u8 allocator[16];
    CTask_construct_base(self, SHandle_none());
    self->table = TextDocument_vtable;
    DocumentParts *parts = (DocumentParts *)_Znwj(sizeof(DocumentParts));
    DocumentParts_construct(parts, allocator);
    self->parts = parts;
}

/* The destructor of a document, three times. */
static inline void destroyDocument(TextDocument *self)
{
    self->table = TextDocument_vtable;
    DocumentParts *parts = self->parts;
    if (parts) {
        Place<CommandList *> first(parts->first), last(parts->last);
        DocumentParts_deleteAll(first, last, DeleteAll());
        DocumentParts_free(parts);
        _ZdlPv(parts);
    }
    CTask_destruct_base(self);
}

void TextDocument_destruct_base(TextDocument *self)
{
    destroyDocument(self);
}

void TextDocument_destruct(TextDocument *self)
{
    destroyDocument(self);
}

void TextDocument_delete(TextDocument *self)
{
    destroyDocument(self);
    _ZdlPv(self);
}

void TextDocument_update(TextDocument *self) {}
void TextDocument_begin(TextDocument *self) {}
void TextDocument_draw(TextDocument *self) {}
void TextDocument_end(TextDocument *self) {}
/* Empty function that nothing calls; its purpose is no longer visible. */
void TextDocument_unusedEmptyFirst() {}         /* Empty function that nothing calls; its purpose is no longer visible. */
/* nothing calls these two */
void TextDocument_unusedEmptySecond() {}

/* --- Letters -------------------------------------------------------------------------------------------------------------- */

/* The defaults of a letter: 32 x 32 pixels, white, at once in full brightness, outside of the screen. The two versions differ
 * in the order of the stores and in the shift.
 * matching device: always_inline, the compiler has to repeat the code in both copies. */
static inline __attribute__((always_inline)) void setDefaults(LetterStyle *self)
{
    LetterStyle *style = self;
#ifdef VERSION_SCPS_15096
    f32 one = 1.0f;
    f32 outside = -250.0f;
    f32 zero = 0.0f;
    f32 size = 32.0f;

    style->height = size;
    style->growY = zero;
    style->column = 0;
    style->x = outside;
    self->y = outside;
    style->growX = zero;
    style->width = size;
    style->color = gs_packRgbaq(128, 128, 128, 128, one);
    strcpy(style->font, (const char *)fontFiles_getMainName());

    style->fadeInStep = 8;
    style->scaleY = one;
    style->scaleX = one;
    style->mode = 3;
    style->fadeInLimit = 255;
    style->blinks = 0;
    style->colored = 1;
    style->entrance = 0;
    style->effect = 2;
    style->fadeIn = 0;
    style->visible = 1;
    style->fadeStep = 16;
    style->motion = 0;
    style->q = 255;
    style->alpha = 255;
    style->blue = 255;
    style->green = 255;
    style->red = 255;
    style->fadeStart = 0;
    style->delay = 0;
#else
    f32 zero = 0.0f;
    f32 one = 1.0f;

    style->growY = zero;
    style->growX = zero;
    style->column = 0;
    style->x = -250.0f;
    self->y = -250.0f;
    style->height = 32.0f;
    style->width = 32.0f;
    style->color = gs_packRgbaq(128, 128, 128, 128, one);
    strcpy(style->font, (const char *)fontFiles_getMainName());

    style->fadeInStep = 8;
    style->shift = zero;
    style->scaleY = one;
    style->scaleX = one;
    style->mode = 3;
    style->colored = 1;
    style->entrance = 0;
    style->effect = 2;
    style->fadeIn = 0;
    style->visible = 1;
    style->fadeStep = 16;
    style->fadeInLimit = 255;
    style->motion = 0;
    style->q = 255;
    style->alpha = 255;
    style->blue = 255;
    style->green = 255;
    style->red = 255;
    style->fadeStart = 0;
    style->delay = 0;
    style->blinks = 0;
#endif
}

void LetterStyle_construct_base(LetterStyle *self)
{
    setDefaults(self);
}

void LetterStyle_construct(LetterStyle *self)
{
    setDefaults(self);
}

/* Gives a letter one of the ready-made looks. All but the last one color it with one color. */
void LetterStyle_setLook(LetterStyle *self, s32 look)
{
    s32 red, green, blue;
    f32 q;
    /* matching device: volatile, so that the members are stored in the written order. */
    switch (look) {
    case TEXT_LOOK_RED:
#ifdef VERSION_SCPS_15096
        green = 0;
        self->mode = 2;
        blue = 0;
        red = 200;
#else
        green = 40;
        self->mode = 2;
        blue = 40;
        red = 230;
#endif
        q = 1.0f;
        asm volatile("" : "+f"(q));
setColor:
        self->color = gs_packRgbaq(red, green, blue, 128, q);
        self->colored = 1;
        break;
    case TEXT_LOOK_BLUE:
        green = 20;
        self->mode = 2;
        asm volatile("" : : "m"(self->mode));
        q = 1.0f;
        red = 20;
setBlue:
        blue = 128;
        goto setColor;
    case TEXT_LOOK_OWN:
        self->colored = 1;
        asm volatile("" : : "m"(self->colored));
        self->mode = 2;
        break;
    case TEXT_LOOK_WHITE:
        green = 128;
        self->mode = 2;
        asm volatile("" : : "m"(self->mode));
        q = 1.0f;
        red = 128;
        goto setBlue;
    case TEXT_LOOK_PLAIN:
        self->mode = 3;
        self->color = gs_packRgbaq(128, 128, 128, 128, 1.0f);
        self->colored = 0;
        break;
    }
}

void LetterMotion_construct(void *self, void *motion);  /* constructor of a motion */
struct MotionState *LetterMotion_getState(void *motion);

/* A letter with the code and the style that the label gives it. If the style has a motion, the letter gets one of its own. */
static inline __attribute__((always_inline)) void constructLetter(CSpr *self, u16 id, const LetterStyle *style)
{
    /* matching device: preserve the 16-byte local slot below the saves. */
    u128 scratch;
    __asm__("" : "=m"(scratch));
    Words pair, ones;
    CTask_construct_base(self, SHandle_none());
    self->table = CSpr_vtable;
    self->style = *style;
    const int level = 255;
    /* matching device: keep the float stores together after setting up the receiver and the level. */
    __asm__("swc1 %2,%0\n\tswc1 %2,%1"
            : "=m"(self->offsetX), "=m"(self->offsetY)
            : "f"(0.0f), "r"(self), "r"(level)
            : "memory");
    self->code = id;
    self->moves.first = 0;
    self->moves.last = 0;
    self->moves.limit = 0;
    self->frame = 0;
    self->fade = level;
    self->begins = 1;
    CTask_setSubname(self, "CSpr");
    self->rest = level;
    self->shown = 1;
    self->pulse = 0;
    /* matching device: duplicate the float bits in both pairs. */
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(1.0f));
    ones = __builtin_mips5900_ppacw(pair, pair);
    *(Words *)&self->tint = ones;
    /* matching device: keep the packed vector live between its two stores. */
    __asm__("" : "+r"(ones));
    self->leaves = 0;
    self->opacity = 1.0f;
    self->unknown_F0 = 1.0f;
#ifndef VERSION_SCPS_15096
    self->advance = 16.0f;
#endif
    *(Words *)&self->shade = ones;
    self->centred = 0;
    self->isReading = 0;
    self->alpha = 0;
    *(TextVector *)&self->box = zeroVector;

    if (self->style.motion) {
        void *item = _Znwj(4);
        LetterMotion_construct(item, (void *)self->style.motion);
        self->motion = (void **)item;
        ((s32 *)LetterMotion_getState(item))[8] = self->style.column;     /* MotionState.unknown_20: the column as a whole number */
    } else {
        self->motion = 0;
    }
}

void CSpr_construct_base(CSpr *self, u16 id, const LetterStyle *style)
{
    constructLetter(self, id, style);
}

void CSpr_construct(CSpr *self, u16 id, const LetterStyle *style)
{
    constructLetter(self, id, style);
}

struct LetterMotion;
void LetterMotion_destruct(void **motion);              /* its destructor */
/* matching device: the third argument is an empty object in the definition. */
void std_destroyPointers_Vector(TextVector *first, TextVector *last, s32);
void std_deallocate_Vector(TextVector *first, s32 count);

/* The destructor of a letter, three times: frees its motion and its moves. The task is the base class of the letter. */
}
struct LetterTask : CSpr {
    ~LetterTask() { CTask_destruct_base(this); }
};

struct Letter : LetterTask {
    ~Letter()
    {
        table = CSpr_vtable;
        void **motion = this->motion;
        if (motion) {
            LetterMotion_destruct(motion);
            _ZdlPv(motion);
            this->motion = 0;
        }
        std_destroyPointers_Vector(moves.first, moves.last, 0);
        std_deallocate_Vector(moves.first, moves.limit - moves.first);
    }
};
extern "C" {

void CSpr_destruct_base(CSpr *self)
{
    ((Letter *)self)->~Letter();
}

void CSpr_destruct(CSpr *self)
{
    ((Letter *)self)->~Letter();
}

void CSpr_delete(CSpr *self)
{
    ((Letter *)self)->~Letter();
    _ZdlPv(self);
}

void CSpr_beginFade(CSpr *self)
{
    self->fade = self->style.fadeStart;
}

void LetterMotion_update(void **motion);              /* one frame of a motion */
u8 textSystem_showsReadings();                             /* are readings shown? */
#ifndef VERSION_SCPS_15096
extern s8 D_0073A068, D_0073A070;               /* have the two constants below been made? */
extern TextVector D_0073A080, D_0073A090;       /* 1 and a third, twice */
#endif

/* Two numbers as a vector. */
static inline TextVector pairOf(f32 x, f32 y)
{
    Words low, high;
    /* matching device: the two intermediate ppacw pairs feed the final vector pack */
    __asm__("ppacw %0,%1,%2" : "=r"(low) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(0.0f), "r"(0.0f));
    return (TextVector)__builtin_mips5900_ppacw(high, low);
}

/* The first number of a vector. */
static inline f32 lowOf(Words v)
{
    f32 f;
    /* matching device: extract the low word of the vector */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* A number between 0 and the limit. */
static inline s32 clampTo(s32 value, s32 limit)
{
    Words lo;
    s32 x, y;
    /* matching device: packed integer min and max followed by signed low-word reads */
    __asm__("pmaxw %0,%1,%2" : "=r"(lo) : "r"(value), "r"(0));
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(lo));
    s32 clamped = limit;
    __asm__("pminw %0,%1,%0" : "+r"(clamped) : "r"(x));
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(clamped));
    return y;
}

/* One frame of a letter: it grows to its full size, blinks, fades in, or fades out after its label has let it go; then the
 * color is worked out. A letter that has faded out removes itself. */
void CSpr_update(CSpr *self)
{
    KeepsFrame guard;
    ++self->frame;
    if (self->begins) {
        self->begins = 0;
        CSpr_beginFade(self);
    }
    self->fade += self->style.fadeStep;
    if (self->fade >= 256)
        self->fade = 255;
    if (self->motion)
        LetterMotion_update(self->motion);

#ifdef VERSION_SCPS_15096
    self->style.growX += (1.0f - self->style.growX) * 0.3333333f;
    self->style.growY += (1.0f - self->style.growY) * 0.3333333f;
#else
    if (!D_0073A068) {
        D_0073A080 = pairOf(1.0f, 1.0f);
        D_0073A068 = 1;
    }
    if (!D_0073A070) {
        D_0073A090 = pairOf(0.33333f, 0.33333f);
        D_0073A070 = 1;
    }
    TextVector pos = pairOf(self->style.growX, self->style.growY);
    TextVector diff = __builtin_mips5900_vsub(15, D_0073A080, pos, diff);
    TextVector offset = __builtin_mips5900_vmul(15, diff, D_0073A090, offset);
    self->style.growX += lowOf((Words)offset);
    self->style.growY += lowOf(__builtin_mips5900_prot3w((Words)offset));
#endif

    if (self->leaves) {
        self->rest -= 32;
        self->rest = clampTo(self->rest, 255);
    }
    if (!self->style.blinks)
        self->pulse = 255;
    else
        self->pulse = (self->pulse + 10) & 255;
    self->style.fadeIn += self->style.fadeInStep;
    self->style.fadeIn = clampTo(self->style.fadeIn, self->style.fadeInLimit);
    s32 opacity = self->style.fadeIn * self->pulse >> 8;
    opacity = opacity * self->rest >> 8;
    opacity = (s32)(opacity * self->opacity);
    s32 visible = 1;
    if (self->isReading)
        visible = textSystem_showsReadings() != 0;
    if (visible) {
#ifdef VERSION_SCPS_15096
        if (self->opacity != 0.0f) {
            Words pair;
            /* matching device: duplicate the scale into both word pairs. */
            __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(256.0f));
            TextVector scale = (TextVector)__builtin_mips5900_ppacw(pair, pair);
            Words factors = (Words)__builtin_mips5900_vmul(15, *(TextVector *)&self->tint, scale, scale);
            Words upper = (Words)__builtin_mips5900_pcpyud((Doublewords)factors, (Doublewords)(s128)0);
            /* matching device: retain both field addresses across the channel multiplications. */
            register s32 *state asm("s6") = &self->alpha;
            register Color *color asm("s5") = &self->style.color;
            asm("" : "+r"(state), "+r"(color));
            s32 r = (s32)lowOf(factors);
            f32 z;
            /* matching device: read Z before rotating the upper pair in place. */
            asm("sll %0,%1,0\n\tprot3w %1,%1" : "=&r"(z), "+r"(upper));
            s32 b = (s32)z;
            s32 g = (s32)lowOf(__builtin_mips5900_prot3w(factors));
            s32 a = (s32)lowOf(upper);
            self->alpha = ((opacity * a >> 8) * self->fade) >> 8;
            s32 red = (s32)((self->style.red * r) >> 8);
            s32 green = (s32)((self->style.green * g) >> 8);
            s32 blue = (s32)((self->style.blue * b) >> 8);
            u64 result = gs_packRgbaq(red, green, blue, *state, (f32)self->style.q);
            /* matching device: prepare the flag before storing the result. */
            s32 shown = 1;
            asm("" : "+r"(shown) : : "memory");
            *color = result;
            SET_TEXT_FLAG(self->shown, shown);
        }
#else
        if (self->opacity != 0.0f)
            CSpr_updateColor(self, opacity);
#endif
    } else {
        self->style.color = gs_packRgbaq(0, 0, 0, 0, 0.0f);
        self->alpha = 0;
        self->shown = 0;
    }
    if (self->rest <= 0)
        CTask_kill(self);
}

/* Stands for "as it is" where a place is given: the greatest number of the EE, 0x7FFFFFFF. */
#define SAME_PLACE 6.8056469327705772e+38f

/* Changes the place of the letter. A coordinate that is SAME_PLACE stays as it is. */
void CSpr_setPlace(CSpr *self, f32 x, f32 y)
{
    if (x != SAME_PLACE)
        self->style.x = x;
    if (y != SAME_PLACE)
        self->style.y = y;
}

void CSpr_setVisible(CSpr *self, s32 on)
{
    SET_TEXT_FLAG(self->style.visible, on);
}

void std_vector_Vector_insertAux(void *moves, TextVector *place, const TextVector *value);    /* vector insert */

/* Sets one of the moves of the letter; the list grows if it is too short. */
void CSpr_setMove(CSpr *self, u32 index, TextVector value)
{
    for (;;) {
        void *moves = &self->moves;
        TextVector *end = self->moves.last;
        TextVector *begin = self->moves.first;
        if (index < (u32)(end - begin)) {
            /* matching device: keep the base separate from the scaled index. */
            asm("" : "+r"(begin));
            *(TextVector *)((u8 *)begin + (index << 4)) = value;
            return;
        }

        TextVector initial;
        /* matching device: store the default element in the capacity test slot. */
        asm("sqc2 %1,%0" : "=m"(initial) : "j"(zeroVector));
        if (end != self->moves.limit) {
            if (end)
                *end = zeroVector;
            self->moves.last = end + 1;
        } else {
            std_vector_Vector_insertAux(moves, end, &initial);
        }
    }
}

/* What a motion (text_motion) adds to a letter. */
struct MotionState { TextVector scale, offset; f32 unknown_20, alpha; };

MotionState *LetterMotion_getState(void *motion);       /* the present state of a motion */
#ifdef VERSION_SCPS_15096
LetterSprite *textSystem_addLetter(s32 code, const String &font); /* adds the picture of a letter to the list of the frame */
#else
LetterSprite *textSystem_addLetter(s32 code);          /* adds the picture of a letter to the list of the frame */
#endif

static inline TextVector pack(f32 x, f32 y, f32 z = 0.0f, f32 w = 0.0f)
{
    Words low, high;
    /* matching device: pack the floating-point pairs in general registers. */
    asm("ppacw %0,%1,%2" : "=r"(low) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(z));
    return (TextVector)__builtin_mips5900_ppacw(high, low);
}

static inline TextVector pair(f32 x, f32 y, Words zeros)
{
    Words low;
    /* matching device: reuse the packed zeros for the upper pair. */
    asm("ppacw %0,%1,%2" : "=r"(low) : "r"(y), "r"(x));
    return (TextVector)__builtin_mips5900_ppacw(zeros, low);
}

static inline f32 laneX(TextVector v)
{
    f32 value;
    /* matching device: extract the low word of a vector. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

static inline f32 laneY(TextVector v) { return laneX((TextVector)__builtin_mips5900_prot3w((Words)v)); }
static inline TextVector addVectors(TextVector a, TextVector b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline TextVector multiplyVectors(TextVector a, TextVector b) { return __builtin_mips5900_vmul(15, a, b, a); }

static inline f32 centeredX(TextVector v)
{
    f32 value;
    /* matching device: transfer the low word through t6 in the centered case. */
    register s32 word asm("t6");
    asm("sll %0,%1,0" : "=r"(word) : "r"(v));
    asm("mtc1 %1,%0" : "=f"(value) : "r"(word));
    return value;
}

static inline f32 centeredY(TextVector v)
{
    TextVector rotated = (TextVector)__builtin_mips5900_prot3w((Words)v);
    /* matching device: keep the rotated word in t7 until the float transfer. */
    register f32 word asm("t7");
    asm("sll %0,%1,0" : "=r"(word) : "r"(rotated));
    return word;
}

#ifdef VERSION_SCPS_15096
/* Places a letter that slides from an anchor, the middle or the right end of the screen, to its own position. The two
   cases that use it share the code from the load of the X position onward. */
static inline void setCenteredPosition(CSpr *self, LetterSprite *sprite, TextVector delta, f32 ratio, f32 anchor)
{
    /* matching device: take the Y lane to f1 in each case, before the shared part. */
    register f32 dy asm("$f1") = laneY(delta);
    f32 py = self->style.y;
    /* matching device: the inverse ratio is made in f3 in each case. */
    register f32 inverse asm("$f3") = 1.0f - ratio;
    f32 px = self->style.x;
    /* matching device: the first argument is set after the load of the Y position. */
    asm("" : "+r"(sprite) : "f"(py));
    f32 posY = py + dy;

    /* matching device: finish the Y addition before the subtraction. */
    asm("" : "+f"(anchor) : "f"(posY) : "memory");
    f32 distance = anchor - px;
    f32 ox = self->offsetX;
    f32 dx;
    /* matching device: the X lane passes through t6, between the loads of the two offsets. */
    asm volatile("sll %0,%1,0" : "=r"(dx) : "r"(delta) : "t7");
    f32 oy = self->offsetY;
    /* matching device: multiply after the load of the Y offset. */
    asm("" : "+f"(distance) : "f"(oy));
    LetterSprite_setPosition(sprite, px + distance * inverse + dx + ox, posY + oy);
}

/* Places a letter whose X position grows with the ratio. */
static inline void setScaledPosition(CSpr *self, LetterSprite *sprite, TextVector delta, f32 ratio)
{
    f32 lowWord;
    /* matching device: the X lane passes through t6. */
    asm("sll %0,%1,0" : "=r"(lowWord) : "r"(delta) : "t4", "t5");
    f32 dx = lowWord;
    f32 oy = self->offsetY;
    /* matching device: hold the X offset in f1. */
    register f32 ox asm("$f1") = self->offsetX;
    /* matching device: two empty statements keep the transfer of the X lane in front of the load of the Y offset. */
    asm("" : "+f"(oy) : "f"(dx));
    asm("" : "+f"(dx) : "f"(oy));
    LetterSprite_setPosition(sprite, self->style.x * ratio + dx + ox, self->style.y + laneY(delta) + oy);
}

#endif

/* Makes the picture of the letter for this frame: at its place, moved by its moves and its motion, with its size and its
 * color. With an entrance it stands on the way to its place and is narrower (text_getEntranceRatio
 * says how far it has come).
 * The Japanese version asks for the picture with the name of the font, does not test the answer, and adds up plain numbers. */
#ifdef VERSION_SCPS_15096
void CSpr_draw(CSpr *self)
{
    if (self->opacity == 0.0f)
        return;

    TextVector delta = zeroVector;
    Place<TextVector> it(self->moves.first);
    Place<TextVector> last(self->moves.last);
    TextVector *move = it.item;
    s32 id = self->code;
    if (it != last) {
        /* matching device: materialize the iterator before entering the loop. */
        asm("" : : "m"(it));
        delta = zeroVector;
        /* matching device: hold the advanced iterator in t5 across the loop edge. */
        register TextVector *next asm("t5");
        do {
            delta = addVectors(delta, *move);
            next = move + 1;
            move = next;
        } while (next != last.item);
        /* matching device: take the final value from the induction register. */
        asm("" : "+r"(next));
        it.item = next;
    }
    /* matching device: preserve the iterator store on loop exit. */
    asm("" : : "m"(it));
    if (!self->style.visible || self->frame < self->style.delay || !(self->opacity > 0.0f) || self->style.mode <= 0 ||
        !self->shown)
        return;

    void *motionTask = self->motion;
    TextVector scale = pack(1.0f, 1.0f);
    TextVector offset = zeroVector;
    s32 alpha = 255;
    if (motionTask) {
        MotionState *motion = LetterMotion_getState(motionTask);
        scale = motion->scale;
        offset = motion->offset;
        alpha = (s32)(motion->alpha * 255.0f);
        alpha &= 255;
    }
    alpha = alpha * self->alpha >> 8;
    alpha &= 255;
    u64 color = self->style.color & ~(0xFFul << 24);
    if (alpha <= 0)
        return;

    TextString font(self->style.font);
    LetterSprite *sprite = textSystem_addLetter(id, font);
    sprite->effect = self->style.effect;
    sprite->centred = self->centred;
    f32 ratio = text_getEntranceRatio();
    switch (self->style.entrance) {
    case ENTRANCE_NONE:
        LetterSprite_setPosition(sprite, self->style.x + laneX(delta) + laneX(offset) + self->offsetX,
                      self->style.y + laneY(delta) + laneY(offset) + self->offsetY);
        LetterSprite_setSize(sprite, self->style.width * self->style.growX * self->style.scaleX,
                      self->style.height * self->style.growY * self->style.scaleY);
        LetterSprite_setScale(sprite, laneX(scale), laneY(scale));
        break;
    case ENTRANCE_FROM_MIDDLE:
        setCenteredPosition(self, sprite, delta, ratio, 256.0f);
        LetterSprite_setSize(sprite, self->style.width * self->style.scaleX * (ratio * self->style.growX),
                      self->style.height * self->style.growY * self->style.scaleY);
        break;
    case ENTRANCE_FROM_LEFT:
        setScaledPosition(self, sprite, delta, ratio);
        LetterSprite_setSize(sprite, self->style.width * self->style.scaleX * (ratio * self->style.growX),
                      self->style.height * self->style.growY * self->style.scaleY);
        break;
    case ENTRANCE_FROM_RIGHT:
        setCenteredPosition(self, sprite, delta, ratio, 512.0f);
        LetterSprite_setSize(sprite, self->style.width * self->style.scaleX * (ratio * self->style.growX),
                      self->style.height * self->style.growY * self->style.scaleY);
        break;
    }
    TextVector box = pack(sprite->x, sprite->y, sprite->width, sprite->height);
    self->box = (s128)box;
    LetterSprite_setColor(sprite, color | (alpha << 24));
    LetterSprite_setMode(sprite, self->style.mode);
}
#else
void CSpr_draw(CSpr *self)
{
    if (self->opacity == 0.0f)
        return;

    TextVector delta = zeroVector;
    Place<TextVector> it(self->moves.first);
    Place<TextVector> last(self->moves.last);
    TextVector *move = it.item;
    if (it != last) {
        /* matching device: materialize the iterator before entering the loop. */
        asm("" : : "m"(it));
        delta = zeroVector;
        /* matching device: hold the advanced iterator in t5 across the loop edge. */
        register TextVector *next asm("t5");
        do {
            delta = addVectors(delta, *move);
            next = move + 1;
            move = next;
        } while (next != last.item);
        /* matching device: take the final value from the induction register. */
        asm("" : "+r"(next));
        it.item = next;
    }
    /* matching device: preserve the iterator store on loop exit. */
    asm("" : : "m"(it));
    if (!self->style.visible || self->frame < self->style.delay || !(self->opacity > 0.0f) || self->style.mode <= 0 ||
        !self->shown)
        return;

    void *motionTask = self->motion;
    /* matching device: form the reusable zero pair in t7. */
    register Words tmp asm("t7");
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(0.0f), "r"(0.0f));
    Words zeros = tmp;
    TextVector scale = pair(1.0f, 1.0f, zeros);
    TextVector offset = zeroVector;
    s32 alpha = 255;
    if (motionTask) {
        MotionState *motion = LetterMotion_getState(motionTask);
        scale = motion->scale;
        offset = motion->offset;
        alpha = (s32)(motion->alpha * 255.0f);
        alpha &= 255;
    }
    alpha = alpha * self->alpha >> 8;
    alpha &= 255;
    if (alpha <= 0)
        return;

    u32 color = self->style.color & 0xFFFFFF;
    LetterSprite *sprite = textSystem_addLetter(self->code);
    if (!sprite)
        return;
    sprite->effect = self->style.effect;
    sprite->centred = self->centred;
    f32 ratio = text_getEntranceRatio();
    switch (self->style.entrance) {
    case ENTRANCE_NONE: {
        TextVector pos = addVectors(addVectors(addVectors(pair(self->style.x, self->style.y, zeros), delta), offset),
                      pair(self->offsetX, self->offsetY, zeros));
        LetterSprite_setPosition(sprite, laneX(pos), laneY(pos));
        TextVector size = multiplyVectors(multiplyVectors(pair(self->style.width, self->style.height, zeros),
                                                           pair(self->style.growX, self->style.growY, zeros)),
                       pair(self->style.scaleX, self->style.scaleY, zeros));
        LetterSprite_setSize(sprite, laneX(size), laneY(size));
        LetterSprite_setScale(sprite, laneX(scale), laneY(scale));
        break;
    }
    case ENTRANCE_FROM_MIDDLE: {
        /* matching device: keep the inverse ratio in f3 while extracting X. */
        register f32 inv asm("$f3") = 1.0f - ratio;

        f32 posX = self->style.x + (256.0f - self->style.x) * inv + centeredX(delta);
        LetterSprite_setPosition(sprite, posX + self->offsetX, self->style.y + centeredY(delta) + self->offsetY);
        LetterSprite_setSize(sprite, self->style.width * self->style.scaleX * (ratio * self->style.growX),
                      self->style.height * self->style.growY * self->style.scaleY);
        break;
    }
    case ENTRANCE_FROM_LEFT:
        LetterSprite_setPosition(sprite, self->style.x * ratio + laneX(delta) + self->offsetX,
                                 self->style.y + laneY(delta) + self->offsetY);
        LetterSprite_setSize(sprite, self->style.width * self->style.scaleX * (ratio * self->style.growX),
                      self->style.height * self->style.growY * self->style.scaleY);
        break;
    case ENTRANCE_FROM_RIGHT: {
        /* matching device: retain the Y component in f4 through the position load. */
        register f32 dy asm("$f4") = laneY(delta);
        f32 posY = self->style.y + dy;
        f32 dx = laneX(delta);

        LetterSprite_setPosition(sprite, self->style.x + (512.0f - self->style.x) * (1.0f - ratio) + dx + self->offsetX,
                      posY + self->offsetY);
        LetterSprite_setSize(sprite, self->style.width * self->style.scaleX * (ratio * self->style.growX),
                      self->style.height * self->style.growY * self->style.scaleY);
        break;
    }
    }
    TextVector box = pack(sprite->x, sprite->y, sprite->width, sprite->height);
    self->box = (s128)box;
    LetterSprite_setColor(sprite, color | ((u32)alpha << 24));
    LetterSprite_setMode(sprite, self->style.mode);
}
#endif

/* The place and the size on the screen, as they were in the last frame. */
s128 CSpr_getBox(CSpr *self)
{
    return self->box;
}

/* How far a narrow letter was moved to the middle of its place. The Japanese version has neither the function nor the member. */
#ifndef VERSION_SCPS_15096
f32 CSpr_getShift(CSpr *self)
{
    return self->style.shift;
}
#endif

/* Before the first update: takes the color of the letter apart. The Japanese version has all 64 bits of it, the later ones have
 * lost Q. */
void CSpr_begin(CSpr *self)
{
    Color color = self->style.color;
#ifdef VERSION_SCPS_15096
    self->style.red = color & 0xFF;
    self->style.green = (color >> 8) & 0xFF;
    self->style.blue = (color >> 16) & 0xFF;
    /* matching device: keep the 64-bit store before the low-word reload. */
    *(volatile Color *)&self->style.alpha = (color >> 24) & 0xFF;
    self->style.q = color >> 32;
    self->style.fadeInLimit = *(volatile u32 *)&self->style.alpha;
#else
    self->style.q = 0x80;
    u8 red = color & 0xFF;
    u32 alpha = color >> 24;
    self->style.alpha = alpha;
    self->style.green = (color >> 8) & 0xFF;
    self->style.blue = (color >> 16) & 0xFF;
    self->style.fadeInLimit = alpha;
    self->style.red = red;
#endif
}

void CSpr_move(CSpr *self, f32 x, f32 y)
{
    self->style.x += x;
    self->style.y += y;
}

void CSpr_setOffset(CSpr *self, f32 x, f32 y)
{
    self->offsetX = x;
    self->offsetY = y;
}

/* Lets the letter fade out within 8 frames; CSpr_update removes it then. */
void CSpr_leave(CSpr *self)
{
    self->leaves = 1;
}

void CSpr_end(CSpr *self) {}

/* Does nothing; called each time a style of texts has got new values. */
/* --- Styles --------------------------------------------------------------------------------------------------------------- */

void TextStyle_onChanged(TextStyle *self) {}

static inline TextName noName()
{
    TextName name;
    name.lo = 0;
    name.hi = 0;
    return name;
}

/* The two versions set the same defaults, but for the spacing and the gap, and they store them in another order.
   matching device: the shared body has to be expanded in both copies of the constructor. */
#ifdef VERSION_SCPS_15096
static inline __attribute__((always_inline)) void setStyleDefaults(TextStyle *self)
{
    self->dx = 0.0f;
    self->height = self->width = 32.0f;
    self->sizeY = self->sizeX = 0.7f;
    self->scaleY = self->scaleX = 1.0f;
    self->readingScale = 1.0f;
    self->nextPageX = self->nextPageY = 0.9f;
    self->nextPagePlace.lo = 0;
    self->nextPagePlace.hi = 0;
    self->x = 10.0f;
    self->y = 50.0f;
    self->spacing = 2.0f;
    self->leading = 8.0f;
    self->unknown_3A = 3;
    self->source = 1;
    self->rate = 5.0f;
    self->fadeStart = 255;
    self->dy = 0;
    self->blinks = false;
    self->file = 0;
    self->centred = false;
    self->readingX = 0.0f;
    self->fadeStep = 0;
    self->colorChanged = 0;
    self->readingY = 0.0f;
    self->readingSpacing = 1.0f;
    self->offsetX = self->offsetY = self->dx;
    self->name = noName();
    TextStyle_resetColor(self);
}
#else
static inline __attribute__((always_inline)) void setStyleDefaults(TextStyle *self)
{
    self->spacing = 0.0f;
    self->scaleY = self->scaleX = 1.0f;
    self->height = self->width = 32.0f;
    self->readingScale = 1.0f;
    self->sizeY = self->sizeX = 0.7f;
    self->nextPageX = self->nextPageY = 0.9f;
    self->nextPagePlace.lo = 0;
    self->nextPagePlace.hi = 0;
    self->x = 10.0f;
    self->y = 50.0f;
    self->leading = 8.0f;
    self->unknown_3A = 3;
    self->rate = 5.0f;
    self->source = 1;
    self->fadeStart = 255;
    self->dx = 0;
    self->dy = 0;
    self->blinks = false;
    self->file = 0;
    self->centred = false;
    self->gap = 0.0f;
    self->readingX = 0.0f;
    self->fadeStep = 0;
    self->colorChanged = 0;
    self->readingY = 0.0f;
    self->readingSpacing = 1.0f;
    self->offsetX = self->offsetY = self->spacing;
    self->name = noName();
    TextStyle_resetColor(self);
}
#endif

/* The constructor of a style, twice: the defaults, then what the file says about the name. */
void TextStyle_construct_base(TextStyle *self, TextName name)
{
    setStyleDefaults(self);
    TextStyle_load(self, name);
}

void TextStyle_construct(TextStyle *self, TextName name)
{
    setStyleDefaults(self);
    TextStyle_load(self, name);
}

/* A name as TextStyle_load compares it.
 * matching device: a class with a copy constructor makes a copy for each comparison. */
struct NameKey {
    s128 lo, hi;
    NameKey() {}
    NameKey(const NameKey &other) { *this = other; }
    bool operator==(NameKey other) const { return sameNameAsm2(lo, other.lo) && sameNameAsm2(hi, other.hi); }
};
s32 letterMotion_findKind(NameKey name);                /* the number of a motion */

/* A style as it stands in the file font_desc.exdb. The later versions do not read the second scale any more. */
struct StyleRecord {
    TextName name;
    TextName nextPagePlace;
    NameKey motion;
    f32 readingY, readingSpacing, readingX, leading, height, sizeY, readingScale, rate;
#ifndef VERSION_SCPS_15096
    f32 gap; /* not in the Japanese version */
#endif
    f32 spacing, width, sizeX, nextPageX, offsetX, scaleX, nextPageY, offsetY, scaleY;
    s32 fadeStart, fadeStep;
};

s32 Exdbfont_desc_getTypeName();                            /* the group of the tables that stay in memory */
void *configPool_findTable(const char *name, s32 group); /* the table of a file */
StyleRecord *Exdbfont_desc_findRow(void *table, const TextName &name); /* its row with this name */

/* Reads the row of font_desc.exdb with this name into the style. An empty name changes nothing; without such a row the letters
 * are there at once. A style called "default" does not keep its name, so that TextLabel_setScale works on it. */
void TextStyle_load(TextStyle *self, const TextName &name)
{
    NameKey key;
    s128 lo = name.lo;
    key.lo = lo;
    /* matching device: complete the first store before testing the low half. */
    asm("" : "+r"(lo) :: "memory");
    s128 hi = name.hi;
    key.hi = hi;
    NameKey *saved = &key;
    /* matching device: preserve the address of the local name. */
    asm("" : "+r"(saved));
    s32 empty = sameNameAsm2(lo, 0) && sameNameAsm2(hi, 0);
    if (!(u8)empty) {
        void *table = configPool_findTable("font_desc.exdb", Exdbfont_desc_getTypeName());
        if (table) {
            StyleRecord *record = Exdbfont_desc_findRow(table, *(TextName *)&key);
            if (record) {
                /* The Japanese version reads the second scale too, and the sizes in the other order. */
#ifdef VERSION_SCPS_15096
                self->scaleY = record->scaleY;
                self->scaleX = record->scaleX;
                self->nextPagePlace = record->nextPagePlace;
                self->sizeY = record->sizeY;
                self->sizeX = record->sizeX;
#else
                self->sizeX = record->sizeX;
                self->sizeY = record->sizeY;
                self->nextPagePlace = record->nextPagePlace;
#endif
                self->leading = record->leading;
                self->spacing = record->spacing;
                self->height = record->height;
                self->width = record->width;
                self->rate = record->rate;
                self->readingY = record->readingY;
                self->readingX = record->readingX;
                self->readingSpacing = record->readingSpacing;
                self->offsetX = record->offsetX;
                self->offsetY = record->offsetY;
                self->nextPageX = record->nextPageX;
                self->nextPageY = record->nextPageY;
                self->readingScale = record->readingScale;
                self->fadeStart = record->fadeStart;
                self->fadeStep = record->fadeStep;
#ifndef VERSION_SCPS_15096
                self->gap = record->gap;
#endif
                self->motion = letterMotion_findKind(record->motion);
                TextStyle_onChanged(self);
            } else {
                self->fadeStep = 0;
                self->fadeStart = 255;
            }
        }
    }

    static const NameText defaultName = {"default"};
    if (!(*saved == *(const NameKey *)&defaultName))
        *(NameKey *)&self->name = *saved;
}
/* Does the style have a name? */
s32 TextStyle_hasName(const TextStyle *self)
{
    s32 empty = 0;
    if (emptyName(self->name.lo))
        empty = emptyName(self->name.hi) != 0;
    return empty ^ 1;
}

/* Grey: the letters appear as they are drawn in the font. */
void TextStyle_resetColor(TextStyle *self)
{
    Color color = gs_packRgbaq(128, 128, 128, 128, 1.0f);
    self->unknown_34 = color;
    self->color = color;
    self->savedColor = color;
}

/* --- Labels: settings and questions ---------------------------------------------------------------------------------------- */

/* Until this frame the place of the text is kept, after its first two frames (TextLabel_setPlace). */
void TextLabel_setSettleFrame(TextLabel *self, s32 frame)
{
    self->panel->settleFrame = frame;
}

/* Each new letter waits so many frames before it is seen. */
void TextLabel_setLetterDelay(TextLabel *self, s32 frames)
{
    self->panel->letterDelay = frames;
}

/* From now on the text follows every new place at once. */
void TextLabel_allowMoving(TextLabel *self)
{
    self->panel->canMove = 1;
}

/* The place and the size of the last letter that was made; zero without one. */
TextVector TextLabel_getLastLetterBox(TextLabel *self)
{
    TextVector box;
    if ((u8)SHandle_isAlive(self->panel->lastLetter))
        box = (TextVector)CSpr_getBox(letterOf(self->panel->lastLetter));
    else
        box = zeroVector;
    return box;
}

void _ZSt20__throw_out_of_rangePKc(const char *);

#ifndef VERSION_SCPS_15096
/* A vector of handles with checked access, which stops the game behind the end. */
struct Handles : HandleList {
    u32 size() const { return last - first; }
    s32 &operator[](u32 i) { return *(first + i); }
    s32 &at(u32 i)
    {
        if (i >= size())
            _ZSt20__throw_out_of_rangePKc("vector");
        return first[i];
    }
};
static inline Handles *lettersOf(TextLabel *self) { return (Handles *)&self->panel->letters; }

static inline s128 withZ(s128 v, f32 z)
{
    s128 high;
    /* matching device: put the new z beside the old high pair, then rotate it into place. */
    asm("pextlw %0,%1,%2" : "=r"(high) : "r"(z), "r"(m2c_ee_pcpyud(v, v)));
    return m2c_ee_pcpyld(m2c_ee_prot3w(high), v);
}

/* The place of the letter with this number, for the cursor of the keyboard: x without the shift of a narrow letter, z is the
 * distance to the next letter. Zero if there is no such letter or it has not been drawn yet. */
s128 TextLabel_getLetterBox(TextLabel *self, u32 index)
{
    if (index < lettersOf(self)->size()) {
        if (getX(CSpr_getBox(letterOf((*lettersOf(self))[index]))) == 0.0f)
            return vectorOf(0.0f, 0.0f, 0.0f, 0.0f);
        s128 position = CSpr_getBox(letterOf(lettersOf(self)->at(index)));
        position = withZ(position, letterOf(lettersOf(self)->at(index))->advance);
        s128 offset = vectorOf(CSpr_getShift(letterOf(lettersOf(self)->at(index))), 0.0f, 0.0f, 0.0f);
        TextVector result;
        result = __builtin_mips5900_vsub(15, (TextVector)position, (TextVector)offset, result);
        return (s128)result;
    }
    return vectorOf(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

/* Looks up the text of a label in its file. */
static inline void findText(TextPanel *panel)
{
    if (panel->style.source == TEXT_FROM_FILE) {
        SHandle_trace(panel->style.file, "");
        panel->entry = (s32)TextFile_find(fileOf(panel->style.file), string_c_str((String *)&panel->key));
        panel->entryCommands = (s32)TextFile_getPart(fileOf(panel->style.file), string_c_str((String *)&panel->key), 0);
        panel->partCount = TextFile_getPartCount(fileOf(panel->style.file), string_c_str((String *)&panel->key));
    }
}

/* The constructor of a label: "file" and "key" say which text it is, and the style how it looks. The spaces between the words
 * get 0.3 of the width of a letter; the Japanese version has no such widths. The compiler wrote it twice; in the first copy
 * it put more code in line. */
void TextLabel_construct_base(TextLabel *self, const char *file, const char *key, const TextStyle *style)
{
    CTask_construct_base(self, SHandle_none());
    self->framesAfterEnd = 0;
    self->table = TextLabel_vtable;
    TextPanel *panel = (TextPanel *)_Znwj(sizeof(TextPanel));
    TextPanel_construct(panel, self, style);
    self->panel = panel;
    String *fileName = (String *)&panel->fileName;
    {
        BareString text;
        /* matching device: a variable and not a default value, which decides its place on the stack. */
        NoAllocator allocator;
        text.create(file, allocator);
        string_assign(fileName, text);
#ifdef VERSION_SCPS_15096
        text.destroy();
#else
        text.destroyInline();
#endif
    }
    String *keyName = (String *)&self->panel->key;
    {
        BareString text;
        NoAllocator allocator;
        text.create(key, allocator);
        string_assign(keyName, text);
        text.destroy();
    }
    TextStyle_assign(&self->panel->style, style);
    TextPanel *made = self->panel;
    if (made->style.source == TEXT_FROM_FILE) {
        SHandle_trace(made->style.file, "");
        const char *text = endedText((String *)&made->key);
        made->entry = (s32)TextFile_find(fileOf(made->style.file), text);
        made->entryCommands = (s32)TextFile_getPart(fileOf(made->style.file), string_c_str((String *)&made->key), 0);
        made->partCount = TextFile_getPartCount(fileOf(made->style.file), string_c_str((String *)&made->key));
    }
    tags_clearBusy();
#ifndef VERSION_SCPS_15096
    TextLabel_setLetterWidth(self, ' ', 0.3f);
#endif
}

void TextLabel_construct(TextLabel *self, const char *file, const char *key, const TextStyle *style)
{
    CTask_construct_base(self, SHandle_none());
    self->framesAfterEnd = 0;
    self->table = TextLabel_vtable;
    TextPanel *panel = (TextPanel *)_Znwj(sizeof(TextPanel));
    TextPanel_construct(panel, self, style);
    self->panel = panel;
    String *fileName = (String *)&panel->fileName;
    {
        TextString text;
        NoAllocator allocator;
        text.create(file, allocator);
        string_assign(fileName, text);
    }
    String *keyName = (String *)&self->panel->key;
    {
        TextString text;
        NoAllocator allocator;
        text.create(key, allocator);
        string_assign(keyName, text);
    }
    TextStyle_assign(&self->panel->style, style);
    findText(self->panel);
    tags_clearBusy();
#ifndef VERSION_SCPS_15096
    TextLabel_setLetterWidth(self, ' ', 0.3f);
#endif
}

f32 TextLabel_getLineHeight(TextLabel *self)
{
    TextPanel *panel = self->panel;
    return panel->style.height + panel->style.leading;
}

void TextLabel_setEffect(TextLabel *self, s32 effect)
{
    self->panel->effect = effect;
}

/* Shows the mark "ui_nextpage" while the text waits for a button. */
void TextLabel_setShowsNextPage(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->showsNextPage, on);
}

/* A button lets all letters of a part come at once. */
void TextLabel_setCanHurry(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->canHurry, on);
}

/* A button ends the whole text (TextLabel_isSkipped). */
void TextLabel_setCanSkip(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->canSkip, on);
}

/* The text goes on to its next part when the voice has ended. */
void TextLabel_followVoice(TextLabel *self)
{
    self->panel->followsVoice = 1;
}

struct NextPageMark;
void Layout_clear(struct NextPageMark *);      /* its destructor */

/* Deletes the mark for the next page. */
static inline void deleteNextPageMark(TextPanel *panel)
{
    if (panel->nextPage) {
        Layout_clear(panel->nextPage);
        struct NextPageMark *mark = panel->nextPage;
        if (mark) {
            Layout_clear(mark);
            _ZdlPv(mark);
        }
        panel->nextPage = 0;
    }
}

/* When the label is removed. */
void TextLabel_onKill(TextLabel *self)
{
    deleteNextPageMark(self->panel);
}

/* A name that is copied as a block.
 * matching device: TextName copies its two halves one by one. */
struct NameCopy {
    s128 lo, hi;
    NameCopy() {}
    NameCopy(const NameCopy &other) { __builtin_memcpy(this, &other, sizeof(NameCopy)); }
};
extern NameCopy D_006DB840, D_006DB860;         /* "none", "not_stop_sound_stream" */
void TextPanel_destruct(TextPanel *self);
s32 tellListeners(const NameCopy &name) asm("tags_onTextEnd");

/* Tells the handlers of tags that the text ends, if the label had a listener, and deletes the panel. */
static inline __attribute__((always_inline)) void destroyLabel(TextLabel *self)
{
    NameCopy name;
    NameCopy none = D_006DB840;
    /* matching device: the table is stored behind the copy of the name. */
    asm("" : "=m"(self->table) : "m"(none.lo));
    self->table = TextLabel_vtable;
    name.hi = name.lo = 0;
    register TextPanel *panel asm("t4") = self->panel;
    asm("" : "+r"(panel) : : "a0");
    s32 same = 0;
    if (sameName(panel->listener.lo, none.lo))
        same = sameName(panel->listener.hi, none.hi) != 0;
    if ((u8)same)
        name = NameCopy(D_006DB860);
    tellListeners(name);
    TextPanel *owned = self->panel;
    if (owned) {
        TextPanel_destruct(owned);
        _ZdlPv(owned);
    }
    CTask_destruct_base(self);
}
void TextLabel_destruct_base(TextLabel *self) { destroyLabel(self); }

void TextLabel_destruct(TextLabel *self) { destroyLabel(self); }

void TextLabel_delete(TextLabel *self) { destroyLabel(self); _ZdlPv(self); }

/* The name that all handlers of tags are told before they get a word of this text. */
void TextLabel_setListener(TextLabel *self, TextName name)
{
    self->panel->listener = name;
}

void TextLabel_setDrawMode(TextLabel *self, s32 mode)
{
    self->panel->drawMode = mode;
}

s32 TextLabel_getDrawMode(TextLabel *self)
{
    return self->panel->drawMode;
}

s32 MenuKeys_get(void *buttons, s32 repeat);   /* the button pressed in the menu; 0: a held one counts once */
#ifdef VERSION_SCPS_15096
s32 textButtons_isSkipPressed();
#endif

/* Has the button been pressed that ends the text? */
s32 TextLabel_isSkipped(TextLabel *self)
{
    s32 pressed = 0;
    if (self->panel->canSkip) {
#ifdef VERSION_SCPS_15096
        pressed = textButtons_isSkipPressed();
#else
        pressed = MenuKeys_get(menuKeys, 0) == 9;
#endif
    }
    return pressed;
}

/* Has the text ended, by itself or by the button? */
s32 TextLabel_hasEnded(TextLabel *self)
{
    s32 ended = 0;
    if (self->panel->ended || TextLabel_isSkipped(self))
        ended = 1;
    return ended;
}

void TextLabel_nextCommand(TextLabel *self)
{
    TextPanel *panel = self->panel;
    panel->step = TEXT_STEP_COMMAND;
    panel->command++;
}

/* Finds the document of the text, if the text comes from one. */
void TextLabel_begin(TextLabel *self)
{
    TextPanel *panel = self->panel;
    if (panel->style.source == TEXT_FROM_DOCUMENT) {
        KeepsFrame guard;
        const char *key = endedText((String *)&panel->key);
        TextPanel *names = self->panel;
        panel->document = text_findDocument(endedText((String *)&names->fileName), key);
        SHandle_trace(self->panel->document, "");
    }
}

struct Tints;
void TintList_insert(Tints *self, Place<TextTint *> place, TextTint *const &tint);
void TintList_push(TintList *self, TextTint *const &tint);

/* The list of three tints with its access by number. */
struct Tints {
    TextTint **first, **last, **limit;

    TextTint *&operator[](u32 i) { return *(Place<TextTint *>(first) + i); }
    void push(TextTint *const &tint)
    {
        TextTint **&end = last;
        TextTint **&full = limit;
        if (end != full) {
            new (end) TextTint *(tint);
            ++end;
        } else {
            TintList_insert(this, Place<TextTint *>(last), tint);
        }
    }
};
static inline Tints &shadesOf(TextPanel *panel) { return *(Tints *)&panel->shades; }
static inline Tints &tintsOf(TextPanel *panel) { return *(Tints *)&panel->tints; }

static inline TextTint *makeTint()
{
    TextTint *tint = (TextTint *)_Znwj(sizeof(TextTint));
    TextTint_construct(tint);
    return tint;
}

/* Lets one of the three shades of a text change to a color in so many seconds. A number behind the end stands for the first
 * one. The first call makes the shades. All letters are multiplied by the product of the shades. */
void TextLabel_fadeShade(TextLabel *self, f32 red, f32 green, f32 blue, f32 alpha, f32 seconds, u32 index)
{
    if (shadesOf(self->panel).first == shadesOf(self->panel).last) {
        for (s32 i = 2; i >= 0; i--)
            shadesOf(self->panel).push(makeTint());
    }
    TextPanel *panel = self->panel;
    u32 count = shadesOf(panel).last - shadesOf(panel).first;
    if (!(index < count))
        index = 0;
    if (!(index < count))
        _ZSt20__throw_out_of_rangePKc("vector");
    TextTint *shade = shadesOf(panel)[index];
    if (shade)
        TextTint_fadeTo(shade, vectorOf(red, green, blue, alpha), seconds);
}

/* The same for the tints of a text. CSpr_updateColor multiplies the color of each letter by the product of the tints. */
void TextLabel_fadeTint(TextLabel *self, f32 red, f32 green, f32 blue, f32 alpha, f32 seconds, u32 index)
{
#ifndef VERSION_SCPS_15096
    self->panel->tintFrame = 0;
#endif
    if (tintsOf(self->panel).first == tintsOf(self->panel).last) {
        for (s32 i = 0; i < 3; i++) {
            TextTint *tint = makeTint();
            TintList_push(&self->panel->tints, tint);
        }
    }
    TextPanel *panel = self->panel;
    u32 count = tintsOf(panel).last - tintsOf(panel).first;
    if (!(index < count))
        index = 0;
    if (!(index < count))
        _ZSt20__throw_out_of_rangePKc("vector");
    TextTint *tint = tintsOf(panel)[index];
    if (tint)
        TextTint_fadeTo(tint, vectorOf(red, green, blue, alpha), seconds);
}

/* How new letters come in (LetterStyle::entrance). No code calls it, so all letters stand at their own place. */
void TextLabel_setEntrance(TextLabel *self, s32 entrance)
{
    self->panel->entrance = entrance;
}

/* Keeps a copy of a given text for the source TEXT_FROM_UTF8. */
void TextLabel_setUtf8Text(TextLabel *self, const char *text)
{
    TextPanel *panel = self->panel;
    panel->given = (char *)textMemory_allocate(strlen(text) + 4, "fntpkt.cc(789)");
    strcpy(self->panel->given, text);
}

#ifndef VERSION_SCPS_15096
/* Keeps a copy of a given text for the source TEXT_FROM_WIDE. */
void TextLabel_setWideText(TextLabel *self, u16 *text)
{
    s32 length = 0;
    u16 *from = text;
    /* matching device: preserve the neighboring load and store order. */
    asm("" : "+r"(from));
    while (*text++)
        ++length;
    TextPanel *panel = self->panel;
    panel->given = (char *)textMemory_allocate(length * 2 + 8, "fntpkt.cc(1735)");
    u16 *to = (u16 *)self->panel->given;
    text = from;
    s32 letter = *text;
    while (letter != 0) {
        text++;
        *to = letter;
        letter = *text;
        to++;
    }
    *to = 0;
}
#endif

/* --- Labels: from the text to its commands --------------------------------------------------------------------------------- */

/* The letters that are being collected: a vector of the C++ library. */
struct LetterBuffer { u16 *first, *last, *limit; };

void LettersList_push(LettersList *self, u16 *const &text);
void CommandList_push(CommandList *self, TextCommand *const &command);
void LetterBuffer_free(u16 *first, u32 count);

static inline TextCommand *makeCommand(s32 type)
{
    TextCommand *command = (TextCommand *)_Znwj(sizeof(TextCommand));
    CRichTextElement_construct(command, type);
    return command;
}

/* Puts a new command behind the others. The first list says which commands the label has to delete. */
static inline void queueCommand(TextPanel *panel, TextCommand *const &command)
{
    CommandList_push(&panel->ownCommands, command);
    CommandList_push(&panel->commands, command);
}
static inline void queueLabelCommand(TextLabel *self, TextCommand *const &command)
{
    CommandList_push(&self->panel->ownCommands, command);
    CommandList_push(&self->panel->commands, command);
}

void LettersList_insert(LettersList *self, Place<u16 *> place, u16 *const &value);
void CommandList_insert(CommandList *self, Place<TextCommand *> place, TextCommand *const &value);

/* Adds a command that shows the collected letters, and empties the buffer. */
void TextPanel_addLetters(TextPanel *self, LetterBuffer *from)
{
    u16 *copy;
    TextCommand *made;
    s32 length = from->last - from->first;
    if (length != 0) {
        s32 i;
        copy = (u16 *)textMemory_allocateCleared(length * 2 + 2, "fntpkt.cc(868)");
        i = 0;
        /* matching device: a loop with jumps, whose body stands behind the end of the function. */
next:
        if (i < (u32)(from->last - from->first))
            goto append;
        {
            u16 **place = self->texts.last;
            if (place != self->texts.limit) {
                if (place)
                    *place = copy;
                self->texts.last = place + 1;
            } else {
                LettersList_insert(&self->texts, Place<u16 *>(place), copy);
            }
            TextCommand **slot = &made;
            TextCommand *command = (TextCommand *)_Znwj(sizeof(TextCommand));
            /* matching device: set up the first argument before the second one. */
            register TextCommand *argument asm("a0") = command;
            asm("" : "+r"(argument));
            CRichTextElement_construct(argument, TEXT_COMMAND_LETTERS);
            *slot = command;
            TextCommand **last = self->ownCommands.last;
            if (last != self->ownCommands.limit) {
                if (last)
                    *last = command;
                self->ownCommands.last = last + 1;
            } else {
                CommandList_insert(&self->ownCommands, Place<TextCommand *>(last), *slot);
            }
            CommandList_push(&self->commands, *slot);
            u16 *begin = from->first;
            u16 *end = from->last;
            memmove(begin, end, 0);
            s32 count = end - begin;
            from->last -= count;
        }
        return;
append:
        {
            /* matching device: apply the byte offset after loading the buffer base. */
            u32 offset = i * 2;
            copy[i] = *(u16 *)((u8 *)from->first + offset);
        }
        ++i;
        goto next;
    }
}

/* Adds a command that shows the collected letters as a reading, and empties the buffer. */
void TextPanel_addReading(TextPanel *self, LetterBuffer *from)
{
    u16 *copy;
    TextCommand *made;
    s32 length = from->last - from->first;
    if (length != 0) {
        s32 i;
        copy = (u16 *)textMemory_allocateCleared(length * 2 + 2, "fntpkt.cc(1073)");
        i = 0;
        /* matching device: a loop with jumps, whose body stands behind the end of the function. */
next:
        if (i < (u32)(from->last - from->first))
            goto append;
        LettersList_push(&self->readings, copy);
        {
            TextCommand **slot = &made;
            TextCommand *command = makeCommand(TEXT_COMMAND_READING);
            *slot = command;
            queueCommand(self, *slot);
            u16 *first = from->first;
            u16 *last = from->last;
            memmove(first, last, 0);
            s32 count = last - first;
            from->last -= count;
        }
        return;
append:
        {
            /* matching device: apply the byte offset after loading the buffer base. */
            u32 offset = i * 2;
            copy[i] = *(u16 *)((u8 *)from->first + offset);
        }
        ++i;
        goto next;
    }
}

s32 string_compare(const void *a, const void *b) throw();        /* compares two strings */
void vector_destroyPointers_String(struct Word *first, struct Word *last, s32); /* destroys the strings of a vector */
void StringVector_free(struct Word *first, s32 count);              /* frees its memory */

/* A string with 16 bytes on the stack. */
struct WordAllocator { WordAllocator() {} char unused; } __attribute__((aligned(16)));
struct Word {
    char *letters;

    Word(const char *text, const WordAllocator &a = WordAllocator()) { string_constructWithCString((String *)this, text, &a); }
    Word(const Word &other) { string_constructCopy((String *)this, *(const String *)&other); }
    ~Word()
    {
        WordAllocator a;
        string_Rep_M_dispose(memory(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    StringMemory *memory() const { return (StringMemory *)letters - 1; }
    const char *text() const { letters[memory()->length] = D_0072BFB4; return letters; }
    bool operator==(const Word &other) const { return string_compare(this, &other) == 0; }
    /* The same in line, as the compiler has it for the first comparison. */
    bool equals(const Word &other) const { return ((const String *)this)->compare(*(const String *)&other) == 0; }
};

/* A vector of strings. */
struct WordList {
    Word *first, *last, *limit;

    u32 size() const { return last - first; }
    Word &at(u32 i)
    {
        if (i >= size())
            _ZSt20__throw_out_of_rangePKc("vector");
        return first[i];
    }
    ~WordList()
    {
        vector_destroyPointers_String(first, last, 0);
        StringVector_free(first, limit - first);
    }
};
WordList text_split(Word text, s32 separator);          /* splits a string */

static inline void setWord(TextCommand *command, const Word &word)
{
    string_assign((String *)&command->word, *(const String *)&word);
}

/* Adds the command for a tag, which consists of a name and a word: <3dc word>, <face word> or <tag word>. */
void TextPanel_addTag(TextPanel *self, const String &tag)
{
    WordList parts = text_split(*(const Word *)&tag, ' ');
    TextCommand *made = 0;
    if (parts.size() != 0) {
        if (parts.at(0).equals(Word("3dc")))
            made = makeCommand(TEXT_COMMAND_3DC);
        else if (parts.at(0) == Word("face"))
            made = makeCommand(TEXT_COMMAND_FACE);
        else if (parts.at(0) == Word("tag"))
            made = makeCommand(TEXT_COMMAND_TAG);
    }
    TextCommand *command = made;
    if (command) {
        if (parts.size() > 1) {
            Word &word = parts.at(1);
            setWord(command, Word(word.text()));
        }
        TextCommand **slot = &made;
        queueCommand(self, *slot);
    }
}

void string_replaceRepeatedChar(void *string, char *first, char *last, u32 count, char letter) throw(); /* replaces letters */
void string_M_mutate(void *string, u32 position, u32 length, u32 newLength) throw();         /* _M_mutate */
void MissingLetters_insert(LetterBuffer *self, u16 *place, const u16 &letter) throw();             /* insert */

/* The letters of a tag, up to its end.
 * matching device: a string without constructor and destructor, which gives the three places on the stack. */
struct TagAllocator { u8 unused[16]; };
struct TagText {
    char *letters;
    u8 unused[12];

    void create(TagAllocator &a)
    {
        letters = D_00772900.share();
        allocator_destruct_Char(&a);
    }
    void destroy(TagAllocator &a)
    {
        string_Rep_M_dispose(memory(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    StringMemory *memory() const { return (StringMemory *)letters - 1; }
    void clear() { string_M_mutate(this, 0, memory()->length, 0); }
    void append(char letter)
    {
        char *end = letters + memory()->length;
        string_replaceRepeatedChar(this, end, end, 1, letter);
    }
};

struct CollectedLetters : LetterBuffer {
    u8 unused[20];

    void create() { first = 0; last = 0; limit = 0; }
    void destroy() { LetterBuffer_free(first, limit - first); }
    u32 size() const { return last - first; }
    void clear()
    {
        u16 *begin = first;
        u16 *end = last;
        memmove(begin, end, 0);
        s32 count = end - begin;
        /* matching device: retain the conversion to an element count before adjusting the end. */
        asm("" : "+r"(count));
        last -= count;
    }
    void append(const u16 &letter)
    {
        if (last != limit) {
            if (last)
                *last = letter;
            ++last;
        } else {
            MissingLetters_insert(this, last, letter);
        }
    }
};

/* The signs of a word with a reading, in both widths. */
static inline bool isOpening(u16 letter) { return letter == '{' || letter == 0xFF5B; }
static inline bool isClosing(u16 letter) { return letter == '}' || letter == 0xFF5D; }
static inline bool isSeparator(u16 letter) { return letter == '|' || letter == 0xFF5C; }

static inline u32 swapRedAndBlue(u32 color)
{
    return (color & 0xFF00FF00) | (((color & 0xFF) << 16) + ((color >> 16) & 0xFF));
}

/* Makes the commands for one part of a text from a file. In such a text <name word> is a tag, and {word|reading} is a word
 * with its reading. */
void TextLabel_readFilePart(TextLabel *self, u32 part)
{
    u32 i;
    String *key = (String *)&self->panel->key;
    char *letters = key->letters;
    u8 end = D_0072BFB4;
    /* matching device: tie the counter initialization to the load of the end sign. The register $0 always reads as zero. */
    register u32 zero asm("$0");
    asm("" : "=r"(zero) : "r"(end));
    i = zero;
    letters[((StringMemory *)letters - 1)->length] = end;
    const char *name = key->letters;
    TextFilePart *head = TextFile_getPart(fileOf(self->panel->style.file), name, part);
    TextFileCommand *command = TextFile_getCommands(fileOf(self->panel->style.file), head);
    if (!head->commandCount)
        return;
    do {
        switch (command->type) {
        case TEXT_COMMAND_LETTERS: {
            const char *source = TextFile_getString(fileOf(self->panel->style.file), command);
            s32 length = strlen(source);
            u16 *text = (u16 *)textMemory_allocateCleared(length * 3, "fntpkt.cc(874)");
            textCode_fromUtf8(source, length, text, length * 3);
            {
                TagText tag;
                TagAllocator allocator;
                CollectedLetters buffer;
                tag.create(allocator);
                buffer.create();
                s32 inTag = 0, inWord = 0, inReading = 0;
                for (u16 *p = text; *p; ++p) {
                    if (*p == '>') {
                        inTag = 0;
                        TextPanel_addTag(self->panel, *(const String *)&tag);
                        tag.clear();
                    } else if (isClosing(*p)) {
                        inWord = 0;
                        TextPanel_addReading(self->panel, &buffer);
                        buffer.clear();
                    }
                    if (inTag) {
                        if (*p < 128)
                            tag.append((char)*p);
                    } else if (*p != '>' && *p != '<' && !isOpening(*p) && !isClosing(*p)) {
                        s32 isLetter = 1;
                        if (inWord && !inReading && isSeparator(*p)) {
                            inReading = 1;
                            isLetter = 0;
                            if (buffer.size()) {
                                --self->panel->readingCount;
                                TextPanel_addLetters(self->panel, &buffer);
                                buffer.clear();
                            }
                        }
                        if (isLetter)
                            buffer.append(*p);
                    }
                    if (*p == '<') {
                        inTag = 1;
                        if (buffer.size())
                            TextPanel_addLetters(self->panel, &buffer);
                    } else if (isOpening(*p)) {
                        inWord = 1;
                        inReading = 0;
                        if (buffer.size())
                            TextPanel_addLetters(self->panel, &buffer);
                        ++self->panel->readingCount;
                    }
                }
                if (buffer.size())
                    TextPanel_addLetters(self->panel, &buffer);
                buffer.destroy();
                /* matching device: keep the allocator address and the head of the part live across the cleanup. */
                asm("" : : "r"(&allocator), "r"(head));
                tag.destroy(allocator);
            }
            textMemory_free(text, "no-specified");
#ifndef VERSION_SCPS_15096
            if (self->panel->resetsColor)
                TextLabel_addPlainColor(self);
#endif
            break;
        }
        case TEXT_COMMAND_5: {
            TextCommand *made = makeCommand(TEXT_COMMAND_5);
            made->value = command->value;
            queueLabelCommand(self, made);
            break;
        }
        case TEXT_COMMAND_2: {
            TextCommand *made = makeCommand(TEXT_COMMAND_2);
            queueLabelCommand(self, made);
            break;
        }
        case TEXT_COMMAND_BLINK: {
            TextCommand *made = makeCommand(TEXT_COMMAND_BLINK);
            queueLabelCommand(self, made);
            break;
        }
#ifdef VERSION_SCPS_15096
        /* The later versions have this case in a function of its own, TextLabel_addColor. */
        case TEXT_COMMAND_COLOR: {
            TextCommand *made = makeCommand(TEXT_COMMAND_COLOR);
            if (command->value == 0)
                self->panel->colored = 0;
            else
                self->panel->colored = 1;
            command->value = fontColors_fromPlainColor(command->value);
            CRichTextElement_setColor(made, swapRedAndBlue(command->value) | 0x80000000);
            queueLabelCommand(self, made);
            break;
        }
#else
        case TEXT_COMMAND_COLOR:
            TextLabel_addColor(self, command->value);
            break;
#endif
        }
        ++command;
    } while (++i < head->commandCount);
}

#ifndef VERSION_SCPS_15096
/* Adds a command that changes the color. A color of 0 is the plain one. */
void TextLabel_addColor(TextLabel *self, s32 color)
{
    TextCommand *made = makeCommand(TEXT_COMMAND_COLOR);
    TextCommand *command = made;
    if (color == 0)
        self->panel->colored = 0;
    else
        self->panel->colored = 1;
    /* matching device: constrain the lifetime of the color. */
    asm("" : "+r"(color));
    u32 own = fontColors_fromPlainColor(color);
    u32 swapped = 0xFF00FF00;
    swapped &= own;
    swapped |= ((own & 0xFF) << 16) + ((own >> 16) & 0xFF);
    CRichTextElement_setColor(command, swapped | 0x80000000);
    queueLabelCommand(self, command);
}
#endif

/* Takes over the commands of a part of a document and turns its texts into letters of 16 bits. */
void TextLabel_readDocumentPart(TextLabel *self, u32 part)
{
    u16 *buffer;
    s32 size;
    /* matching device: keep the capacity in s1 during allocation and decoding, and the number of the part in s2. */
    register s32 capacity asm("s1");
    register u32 position asm("s2") = part;
    asm("" : "+r"(position));
    part = position;
    DocumentParts *parts = ((TextDocument *)SHandle_h2p(self->panel->document))->parts;
    if (part >= (u32)(parts->last - parts->first))
        _ZSt20__throw_out_of_rangePKc("vector");

    /* matching device: compute the byte offset separately in t6. */
    register u32 offset asm("t6") = part * 4;
    asm("" : "+r"(offset));
    CommandList *list = *(CommandList **)((u8 *)parts->first + offset);
    TextCommand **first = list->first;
    /* matching device: use t5 for the cursor at the branch into the loop. */
    register TextCommand **current asm("t5") = first;
    if (first != list->last) {
        TextCommand **it = first;
        /* matching device: keep the saved iterator separate from the first test. */
        asm("" : "+r"(it) : : "memory");
        do {
            TextCommand *command = *current;
            s32 type = command->type;
            /* matching device: keep the lower and upper tests separate for the types 2 to 5. */
            if (type != TEXT_COMMAND_LETTERS) {
                if (type > 0) {
                    if (type < TEXT_COMMAND_FACE)
                        goto append;
                }
            } else {
                size = strlen(command->letters);
                capacity = size * 3;
                /* matching device: finish the capacity calculation before allocation. */
                asm("" : "+r"(capacity));
                buffer = (u16 *)textMemory_allocateCleared(capacity, "fntpkt.cc(1003)");
                textCode_fromUtf8((*it)->letters, size, buffer, capacity);
                LettersList_push(&self->panel->texts, buffer);
            append:
                CommandList_push(&self->panel->commands, *it);
            }
            current = ++it;
        } while (it != list->last);
    }
}

#ifndef VERSION_SCPS_15096
/* Copies a given text (TEXT_FROM_WIDE), which already has letters of 16 bits. */
void TextLabel_readWideText(TextLabel *self)
{
    s32 length = 0;
    TextPanel *source = self->panel;
    /* matching device: read the text through t6. */
    register u16 *letters asm("t6") = (u16 *)source->given;
    asm("" : "+r"(letters));
    u16 next = *letters;
    u16 *start = letters;
    for (;;) {
        letters++;
        if (next == 0)
            break;
        next = *letters;
        length++;
    }
    source->plain = (u16 *)textMemory_allocateCleared(length * 2 + 4, "fntpkt.cc(2064)");
    u16 *from = start;
    TextPanel *panel = self->panel;
    u16 letter = *start;
    u16 *to = panel->plain;
    for (;;) {
        from++;
        if (letter == 0)
            break;
        *to = letter;
        letter = *from;
        to++;
    }
    *to = 0;
    /* matching device: load the address of the copy again behind the last store. The loop below has no effect. */
    asm("" : "=m"(panel->plain) : "m"(*to));
    u16 *end = panel->plain;
    while (*end != 0)
        end++;
}
#endif

/* Turns a given text (TEXT_FROM_UTF8) into letters of 16 bits. */
void TextLabel_readUtf8Text(TextLabel *self)
{
    s32 length = strlen(self->panel->given);
    s32 size = length * 3;
    self->panel->plain = (u16 *)textMemory_allocateCleared(size, "fntpkt.cc(1034)");
    textCode_fromUtf8(self->panel->given, length, self->panel->plain, size);
}

typedef void ReadPart(TextLabel *self, u32 part);

/* Makes the commands or the letters of a part and begins with the first one. */
void TextLabel_beginPart(TextLabel *self, u32 part)
{
    TextPanel_clearPart(self->panel);
    s32 source = self->panel->style.source;
    /* matching device: the two functions for given texts have no use for the number of the part, but get it. */
    if (source == TEXT_FROM_DOCUMENT) {
        TextLabel_readDocumentPart(self, part);
    } else if (source == TEXT_FROM_UTF8) {
        ((ReadPart *)TextLabel_readUtf8Text)(self, part);
#ifndef VERSION_SCPS_15096
    } else if (source == TEXT_FROM_WIDE) {
        ((ReadPart *)TextLabel_readWideText)(self, part);
#endif
    } else if (source == TEXT_FROM_FILE) {
        TextLabel_readFilePart(self, part);
    }
    TextPanel *panel = self->panel;
    panel->command = panel->commands.first;
    panel->text = panel->texts.first;
    panel->nextReading = panel->readings.first;
    panel->step = TEXT_STEP_COMMAND;
}

/* --- Labels: from the commands to the letters ------------------------------------------------------------------------------ */

/* Centres a text: moves the letters of the line and of the page to the left by half the width of the line. */
void TextLabel_centreLine(TextLabel *self)
{
    if (self->panel->style.centred) {
        f32 distance = self->panel->style.dx * 0.5f;
        Place<s32> i;
        for (i = Place<s32>(self->panel->line.first); i != Place<s32>(self->panel->line.last); ++i) {
            if ((u8)SHandle_isAlive(*i)) {
                letterOf(*i)->centred = true;
                s128 offset = vectorOf(-distance, 0.0f, 0.0f, 0.0f);
                CSpr_setMove(letterOf(*i), 0, (TextVector)offset);
            }
        }
        if (self->panel->style.centred) {
            Place<s32> j;
            for (j = Place<s32>(self->panel->page.first); j != Place<s32>(self->panel->page.last); ++j) {
                if ((u8)SHandle_isAlive(*j)) {
                    letterOf(*j)->centred = true;
                    s128 offset = vectorOf(-distance, 0.0f, 0.0f, 0.0f);
                    CSpr_setMove(letterOf(*j), 0, (TextVector)offset);
                }
            }
        }
    }
}

void TextLabel_setBox(TextLabel *self, s128 box)
{
    self->panel->box = box;
}

s128 TextLabel_getBox(TextLabel *self)
{
    return self->panel->box;
}

#ifndef VERSION_SCPS_15096
/* Some letters are shown as others that the fonts have: the hyphen of the keyboard as the sign U+2010 (only in the language
 * 14), the tilde of full width as the wave dash U+301C, and, but for the European languages, the sign for "times" as an X of
 * full width. */
s32 TextLabel_replaceLetter(TextLabel *self, s32 letter)
{
    s32 code = (u16)letter;
    if (language_current == 14 && code == '-')
        return 0x2010;
    if (code == 0xFF5E)
        return 0x301C;
    if (code == 0xD7 && characterSets_getRegion() != FONT_REGION_WEST)
        code = 0xFF38;
    return code;
}
#endif

/* Marks a constructor that the compiler has not put in line. */
struct OutOfLine {};

#ifndef VERSION_SCPS_15096
/* The widths of single letters: a map of the C++ library, a tree of nodes. */
struct LetterWidth {
    const u16 letter;
    f32 width;

    LetterWidth(const u16 &letter, const f32 &width) : letter(letter), width(width) {}
};
struct WidthNode {
    s32 color;
    WidthNode *parent, *left, *right;
    LetterWidth value;
};
struct WidthPlace;
void FactorIterator_construct(WidthPlace *self, WidthNode *node) throw();                      /* constructor of the iterator */
void LetterWidths_copyIterator(WidthPlace *self, const WidthPlace *other) throw();
struct WidthPlace {
    WidthNode *node;

    WidthPlace() {}
    WidthPlace(WidthNode *node) { this->node = node; }
    WidthPlace(WidthNode *node, bool) { this->node = node; }
    WidthPlace(const WidthPlace &other) { node = other.node; }
    WidthPlace(const WidthPlace &other, OutOfLine) { LetterWidths_copyIterator(this, &other); }
    LetterWidth &operator*() const { return node->value; }
    bool operator==(const WidthPlace &other) const { return node == other.node; }
};
struct SmallerLetter { bool operator()(const u16 &a, const u16 &b) const { return a < b; } };
struct LetterWidths;
WidthPlace LetterWidths_lowerBound(LetterWidths *self, const u16 &letter) throw();
WidthPlace LetterWidths_insertNear(LetterWidths *self, WidthPlace place, const LetterWidth &value) throw();
struct LetterWidths {
    WidthNode *head;
    u32 count;
    SmallerLetter compare;

    WidthPlace end() { return WidthPlace(head); }
    SmallerLetter comparison() const { return compare; }
    WidthPlace lowerBound(const u16 &letter) { return LetterWidths_lowerBound(this, letter); }
    WidthPlace insert(WidthPlace place, const LetterWidth &value)
    {
        return LetterWidths_insertNear(this, WidthPlace(place, OutOfLine()), value);
    }
    WidthPlace insertHere(WidthPlace place, const LetterWidth &value) { return LetterWidths_insertNear(this, place, value); }
    f32 &operator[](const u16 &letter)
    {
        WidthPlace i = lowerBound(letter);
        if (i == end() || comparison()(letter, (*i).letter))
            i = insert(i, LetterWidth(letter, f32()));
        return (*i).width;
    }
};

/* Sets the width of one letter, as a part of the full width. */
void TextLabel_setLetterWidth(TextLabel *self, s32 letter, f32 width)
{
    u16 key = letter;
    (*(LetterWidths *)&self->panel->widths)[key] = width;
}

WidthPlace LetterWidths_find(LetterWidths *self, const u16 &letter);
f32 &LetterWidths_get(LetterWidths *self, const u16 &letter);

/* Looks for a width that has been set for the letter. */
bool TextLabel_findLetterWidth(TextLabel *self, s32 letter, f32 *width)
{
    u16 key = letter;
    TextPanel *panel = self->panel;
    s32 count = panel->widthCount;
    LetterWidths *widths = (LetterWidths *)&panel->widths;
    if (count == 0)
        return false;
    if (LetterWidths_find(widths, key) == ((LetterWidths *)&self->panel->widths)->end())
        return false;
    *width = LetterWidths_get((LetterWidths *)&self->panel->widths, key);
    return true;
}

/* From now on each piece of text from the file is followed by a command for the plain color. */
void TextLabel_resetColorAfterText(TextLabel *self)
{
    self->panel->resetsColor = 1;
}
#endif

/* The callers give TextLabel_centreLine a second argument that it does not have. */
typedef void CentreLine(TextLabel *self, s32 unused);

/* Forgets the letters that have been shown since the last wait. */
static inline void clearPage(TextPanel *panel)
{
    s32 *last = panel->page.last;
    s32 *first = panel->page.first;
    /* matching device: set up the first copy of last before the other arguments. */
    register s32 *from asm("a0") = last;
    asm("" : "+r"(first) : "r"(from));
    s32 *tail = HandleList_copy(from, last, first, 0);
    HandleList_destroy(Place<s32>(tail), Place<s32>(panel->page.last), 0);
    s32 count = last - first;
    panel->page.last -= count;
}

struct LetterMeasure { s32 right; s32 unused[3]; s32 advance, left; };
LetterMeasure *letterMetrics_get(u16 letter, void *table);          /* how wide a letter is in a font */
LetterMeasure *letterMetrics_findDefault(u16 letter);                       /* the same for the common font */

static inline s128 boxOfNextLetter(const TextPanel *panel)
{
    return vectorOf(panel->style.x + panel->style.dx + panel->style.offsetX,
                    panel->style.y + panel->style.dy + panel->style.offsetY,
                    panel->style.width * panel->style.sizeX * panel->style.scaleX,
                    panel->style.height * panel->style.sizeY * panel->style.scaleY);
}

/* Destroys the handles of the line, which does nothing, and empties the list.
 * matching device: keep the empty destruction loop in the caller. */
static inline __attribute__((always_inline)) void clearLine(TextPanel *panel)
{
    HandleList &v = panel->line;
    typedef Place<s32> Iter;
    s32 *first = panel->line.first;
    s32 *last = panel->line.last;
    /* matching device: retain the original endpoints across the iterator loop. */
    asm("" : : "r"(last), "r"(first));
    Iter begin((s32 *)first);
    /* matching device: reload the loop bound in t5 after saving the initial iterator. */
    register s32 *bound asm("t5");
    asm("lw %0,4(%2)" : "=r"(bound), "+m"(begin) : "r"(&v), "m"(v.last) : "memory");
    Iter it((s32 *)first);
    Iter end((s32 *)bound);
    for (; it != end; ++it)
        (*it).~s32();
    s32 count = last - first;
    v.last -= count;
}

/* A line break: centres the line that has ended and goes back to the left, one line further down. */
static inline __attribute__((always_inline)) void beginLine(TextLabel *self, bool special)
{
    if (self->panel->style.centred)
        ((CentreLine *)TextLabel_centreLine)(self, special);
    TextPanel *ended = self->panel;
    clearLine(ended);
    /* matching device: reload the letters of the page after updating the line. */
    asm("" : "+m"(ended->page.last), "+m"(ended->page.first));
    clearPage(ended);
    TextPanel *line = self->panel;
    line->style.blinks = 0;
    ++line->letter;
    line->column = 0;
    line->style.dx = 0;
    line->style.dy += line->style.height + line->style.leading;
}

/* Adds the next letter to a text, or begins a new line. "special" is true for a letter of a reading.
 * The Japanese version turns the code into its full-width form and knows no metrics: a letter moves the position on by
 * the full width, a space by half of it. It does not keep a list of all letters either. */
#ifdef VERSION_SCPS_15096
u16 letter_toFontForm(s32 code);                    /* the full-width form of a letter */

void TextLabel_addLetter(TextLabel *self, u16 code, bool special)
{
    if (code == '\n') {
        beginLine(self, special);
        return;
    }

    u16 fullCode = letter_toFontForm(code);
    /* matching device: the record begins at a quadword boundary. */
    LetterStyle info __attribute__((aligned(16)));
    LetterStyle_construct(&info);
    TextPanel *layout = self->panel;
    s32 fadeStart = layout->style.fadeStart;
    s32 effect = layout->effect;
    info.fadeStart = fadeStart;
    s32 motion = layout->style.motion;
    /* matching device: order the first record store and the last parameter load. */
    asm("" : "+m"(layout->style.motion) : "m"(info.fadeStart));
    info.fadeStep = layout->style.fadeStep;
    info.effect = effect;
    info.motion = motion;
    info.column = layout->column;
    s128 box;
    if (special) {
        box = (s128)TextPanel_getReadingBox(layout);
        ++self->panel->readingLetter;
    } else {
        box = boxOfNextLetter(layout);
    }
    if (!special)
        TextLabel_setBox(self, box);

    Words high = (Words)__builtin_mips5900_pcpyud((Doublewords)box, (Doublewords)(s128)0);
    f32 width;
    /* matching device: extract width from the low word of the upper pair. */
    asm("sll %0,%1,0" : "=r"(width) : "r"(high));
    info.width = width;
    Words heightVec = __builtin_mips5900_prot3w(high);
    Words yVec = __builtin_mips5900_prot3w((Words)box);
    f32 y;
    /* matching device: transfer Y through a general register after rotating the packed vector. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(yVec));
    info.y = y;
    f32 height;
    /* matching device: extract height from the rotated upper pair. */
    asm("sll %0,%1,0" : "=r"(height) : "r"(heightVec));
    info.height = height;
    /* matching device: extract X through t5 while the other lanes are stored. */
    register f32 x asm("t5");
    asm("sll %0,%1,0" : "=r"(x) : "r"(box));
    info.x = x;
    /* matching device: keep the panel in t4 until the color loads. */
    register TextPanel *panel asm("t4") = self->panel;
    info.colored = panel->colored;
    info.scaleX = panel->style.scaleX;
    /* matching device: copy the X scale before the remaining integer fields. */
    asm("" : "+m"(panel->entrance), "+m"(panel->letterDelay) : "m"(info.scaleX));
    s32 entrance = panel->entrance;
    f32 scaleY = panel->style.scaleY;
    s32 delay;
    /* matching device: issue the last integer load just after the Y scale. */
    asm("lw %0,%1" : "=r"(delay) : "m"(panel->letterDelay), "f"(scaleY));
    info.entrance = entrance;
    info.scaleY = scaleY;
    info.delay = delay;
    if (panel->fadesIn)
        info.fadeIn = 0;
    else
        info.fadeIn = 255;
    /* matching device: keep the panel live across the alpha selection. */
    asm("" : : "r"(panel));
    if (panel->instant || panel->stays)
        info.growX = info.growY = 1.0f;
    /* matching device: keep the packed color in t5 and the red and green channels in t7 and t6. */
    register u64 color asm("t5") = panel->style.color;
    register u64 red asm("t7") = color & 255;
    register u64 green asm("t6") = ((u8 *)&panel->style.color)[1];
    u64 blue = ((u8 *)&panel->style.color)[2];
    /* matching device: finish both byte loads before narrowing the channels. */
    asm("" : "+r"(green), "+r"(blue));
    s32 r = red;
    s32 g = green;
    s32 b = blue;
    info.color = color;
    if ((r | g | b) == 0) {
        info.mode = 3;
        info.color = gs_packRgbaq(128, 128, 128, 128, 1.0f);
    } else {
        info.mode = 2;
    }
    info.blinks = self->panel->style.blinks;
    if (self->panel->yellow) {
        info.mode = 2;
        info.color = gs_packRgbaq(128, 128, 0, 128, 1.0f);
    }
    if (self->panel->look != -1)
        LetterStyle_setLook(&info, self->panel->look);
    if (TextLabel_getDrawMode(self) == TEXT_DRAW_MODE_1) {
        info.mode = 1;
        info.color = gs_packRgbaq(r, g, b, 128, 1.0f);
    }
    if (special)
        info.visible = 0;

    CSpr *letter = (CSpr *)_Znwj(sizeof(CSpr));
    CSpr_construct(letter, fullCode, &info);
    s32 key;
    /* matching device: reserve the temporary key slot before the handle is created. */
    asm("" : "=m"(key));
    s32 id = CTask_AddTask(self, letter);
    s32 *slot = &id;
    TextPanel *owner = self->panel;
    owner->lastLetter = id;
    if (special) {
        /* matching device: reload the handle from its local copy. */
        asm("" : "+m"(id));
        key = id;
        s32 *keyRef = &key;
        letterOf(key)->isReading = 1;
        if ((u8)SHandle_isAlive(key)) {
            s32 *tail = owner->reading.last, *limit = owner->reading.limit;
            /* matching device: the address of the list is made just before the test, in its delay slot. */
            asm("" : : "r"(limit));
            register HandleList *reading asm("a0") = &owner->reading;
            if (tail != limit) {
                if (tail)
                    *tail = key;
                owner->reading.last = tail + 1;
            } else {
                HandleList_insert(reading, Place<s32>(tail), *keyRef);
            }
        }
        HandleList_push(&owner->page, *keyRef);
    }
    if (!special) {
        TextPanel *line = self->panel;
        TextStyle *style = &line->style;
        f32 scale = fullCode == ' ' ? 0.5f : 1.0f;
        /* matching device: use the address of the style as the base for the spacing calculation. */
        asm("" : : "r"(style));
        style->dx += (style->width + style->spacing) * scale * (style->scaleX * style->sizeX);
        if (line->style.centred)
            HandleList_push(&line->line, *slot);
    }
    if (self->panel->style.centred)
        ((CentreLine *)TextLabel_centreLine)(self, special);
    ++self->panel->letter;
}
#else
/* matching device: here the result has 16 bits. */
u16 replacedLetter(TextLabel *self, s32 letter) asm("TextLabel_replaceLetter");

void TextLabel_addLetter(TextLabel *self, u16 code, bool special)
{
    if (code == '\n') {
        beginLine(self, special);
        return;
    }

    code = replacedLetter(self, code);
    /* matching device: the record begins at a quadword boundary. */
    LetterStyle info __attribute__((aligned(16)));
    LetterStyle_construct(&info);
    TextPanel *layout = self->panel;
    s32 fadeStart = layout->style.fadeStart;
    s32 effect = layout->effect;
    info.fadeStart = fadeStart;
    s32 motion = layout->style.motion;
    /* matching device: order the first record store and the last parameter load. */
    asm("" : "+m"(layout->style.motion) : "m"(info.fadeStart));
    info.fadeStep = layout->style.fadeStep;
    info.effect = effect;
    info.motion = motion;
    info.column = layout->column;
    s128 box;
    if (special) {
        box = (s128)TextPanel_getReadingBox(layout);
        ++self->panel->readingLetter;
    } else {
        box = boxOfNextLetter(layout);
    }
    if (!special)
        TextLabel_setBox(self, box);

    Font *font = (Font *)fonts_findForLetter(code);
    LetterMeasure *metric = 0;
    if (font && font->metrics)
        metric = letterMetrics_get(code - 29, font->metrics);
    if (!metric)
        metric = letterMetrics_findDefault(code - 29);
    if (metric) {
        info.x = getX(box);
        info.shift = (metric->right - metric->left) * 0.03125f * self->panel->style.sizeX * self->panel->style.scaleX;
        info.x += info.shift;
    } else {
        info.x = getX(box);
    }
    Words high = (Words)__builtin_mips5900_pcpyud((Doublewords)box, (Doublewords)(s128)0);
    info.width = getX((s128)high);
    info.height = getX((s128)__builtin_mips5900_prot3w(high));
    info.y = getX((s128)__builtin_mips5900_prot3w((Words)box));

    TextPanel *panel = self->panel;
    info.colored = panel->colored;
    info.scaleX = panel->style.scaleX;
    /* matching device: copy the X scale before the remaining integer fields. */
    asm("" : "+m"(panel->entrance), "+m"(panel->letterDelay) : "m"(info.scaleX));
    f32 yScale = panel->style.scaleY;
    s32 delay;
    /* matching device: issue the last integer load just after the Y scale. */
    asm("lw %0,%1" : "=r"(delay) : "m"(panel->letterDelay), "f"(yScale));
    info.scaleY = yScale;
    info.entrance = panel->entrance;
    info.delay = delay;
    if (panel->fadesIn)
        info.fadeIn = 0;
    else
        info.fadeIn = 255;
    if (panel->instant || panel->stays)
        info.growX = info.growY = 1.0f;
    s32 r = panel->style.color & 255, b = ((u8 *)&panel->style.color)[2], g = ((u8 *)&panel->style.color)[1];
    info.color = panel->style.color;
    if ((r | g | b) == 0) {
        info.mode = 3;
        info.color = gs_packRgbaq(128, 128, 128, 128, 1.0f);
    } else {
        info.mode = 2;
    }
    info.blinks = self->panel->style.blinks;
    if (self->panel->yellow) {
        info.mode = 2;
        info.color = gs_packRgbaq(128, 128, 0, 128, 1.0f);
    }
    if (self->panel->look != -1)
        LetterStyle_setLook(&info, self->panel->look);
    if (TextLabel_getDrawMode(self) == TEXT_DRAW_MODE_1) {
        info.mode = 1;
        info.color = gs_packRgbaq(r, g, b, 128, 1.0f);
    }
    if (special)
        info.visible = 0;

    CSpr *letter = (CSpr *)_Znwj(sizeof(CSpr));
    CSpr_construct(letter, code, &info);
    /* matching device: set up the first argument first. */
    register TextLabel *parent asm("a0") = self;
    asm("" : "+r"(parent));
    register CSpr *child asm("a1") = letter;
    asm("" : "+r"(child) : "r"(parent));
    s32 id = CTask_AddTask(parent, child);
    s32 *slot = &id;
    TextPanel *owner = self->panel;
    owner->lastLetter = id;
    s32 *tail = owner->letters.last, *limit = owner->letters.limit;
    /* matching device: the address of the list is made just before the test, in its delay slot. */
    asm("" : : "r"(limit));
    register HandleList *all asm("a0") = &owner->letters;
    if (tail != limit) {
        /* matching device: reload the ID in the null check delay slot. */
        asm("" : "+m"(id));
        if (tail)
            *tail = id;
        owner->letters.last = tail + 1;
    } else {
        HandleList_insert(all, Place<s32>(owner->letters.last), *slot);
    }

    if (special) {
        s32 key = id;
        s32 *keyRef = &key;
        TextPanel *lists = self->panel;
        letterOf(key)->isReading = 1;
        if ((u8)SHandle_isAlive(key))
            HandleList_push(&lists->reading, *keyRef);
        HandleList_push(&lists->page, *keyRef);
    } else {
        if ((u32)code < 0x1FF || code == 0x2605) {
            f32 scale = 0.0f;
            f32 *found = &scale;
            /* matching device: set up the third argument first. */
            asm("" : "+r"(found));
            if (TextLabel_findLetterWidth(self, code, found)) {
                TextPanel *narrow = self->panel;
                narrow->style.dx += (narrow->style.width + narrow->style.spacing) * scale *
                                    (narrow->style.scaleX * narrow->style.sizeX);
            } else {
                LetterMeasure *m = metric ? metric : letterMetrics_findDefault(code - 29);
                /* matching device: prepare the font argument in the metric test delay slot. */
                register Font *spacingFont asm("a0") = font;
                if (m) {
                    TextPanel *measured = self->panel;
                    f32 before = measured->style.dx;
                    f32 width = (m->right - m->left + m->advance) * 0.03125f;
                    f32 gap = Font_getLetterGap(spacingFont) + self->panel->style.gap;
                    measured->style.dx += width * measured->style.sizeX * measured->style.scaleX;
                    measured->style.dx += gap;
                    f32 advance = self->panel->style.dx - before;
                    letterOf(id)->advance = advance;
                }
            }
        } else {
            buttonPicture_get();
            if (isPicture(code)) {
                TextPanel *wide = self->panel;
                wide->style.dx += (wide->style.width + wide->style.spacing) * 1.2f * (wide->style.scaleX * wide->style.sizeX);
            } else {
                TextPanel *full = self->panel;
                full->style.dx += (full->style.width + full->style.spacing) * (full->style.scaleX * full->style.sizeX);
            }
        }
        if (self->panel->style.centred)
            HandleList_push(&self->panel->line, *slot);
    }
    if (self->panel->style.centred)
        ((CentreLine *)TextLabel_centreLine)(self, special);
    ++self->panel->letter;
}
#endif

/* Goes on behind the letters of a command. */
void TextLabel_endLetters(TextLabel *self)
{
    TextPanel *panel = self->panel;
    panel->command++;
    panel->text++;
}

/* Places a reading above its word and goes on behind it. */
void TextLabel_endReading(TextLabel *self)
{
    TextPanel_placeReading(self->panel);
    TextPanel *panel = self->panel;
    panel->command++;
    panel->nextReading++;
}

#ifndef VERSION_SCPS_15096
/* Adds a command for the plain color. */
void TextLabel_addPlainColor(TextLabel *self)
{
    TextLabel_addColor(self, 0x80000000);
}
#endif

/* The picture of a button that a tag has asked for. It is shown like a letter. */
struct ButtonPicture { u8 isWanted; u8 unused[47]; u16 code; };

void CRichTextElement_onReached(TextCommand *);
void sound_play(const TextName &sound);                      /* plays a sound */
void tags_prepare(const TextName &listener);
s32 tags_handle(const char *word);                            /* tells a word to the handlers of tags */
TextName *tags_getResult(TextName *answer);
s32 textButtons_isHurryPressed();                                            /* has a button been pressed? */
s32 textButtons_isNextPagePressed();
s32 textButtons_isGoOnPressed();
f32 simd_getX(s128 vector);                                 /* its first number */
void *tags_findHandler(const TextName &name);                      /* the handler of tags with this name */
s32 TagHandler_isBusy(void *handler);                               /* is the voice still to be heard? */

/* A copy of the word of a command. */
struct WordCopy { char *letters; u8 unused[12]; };
static inline const char *copyWord(WordCopy &copy, const TextCommand *command)
{
    string_constructCopy((String *)&copy, *(const String *)&command->word);
    copy.letters[((StringMemory *)copy.letters - 1)->length] = D_0072BFB4;
    return copy.letters;
}
static inline void destroyWord(WordCopy &copy, TagAllocator &allocator)
{
    string_Rep_M_dispose((StringMemory *)copy.letters - 1, &allocator);
    allocator_destruct_Char(&allocator);
    allocator_destruct_base_Char(&copy);
}

/* The place and the size of the next letter. */
static inline s128 nextBox(const TextPanel *panel)
{
    return simd_Vector_make(panel->style.x + panel->style.dx + panel->style.offsetX,
                         panel->style.y + panel->style.dy + panel->style.offsetY,
                         panel->style.width * panel->style.sizeX * panel->style.scaleX,
                         panel->style.height * panel->style.sizeY * panel->style.scaleY);
}
static inline bool isSameText(const TextName &a, const TextName &b) { return sameName(a.lo, b.lo) && sameName(a.hi, b.hi); }

/* Shows the mark for the next page and waits for a button. */
static inline void beginWait(TextLabel *self, s32 step)
{
    s128 box = TextLabel_getBox(self);
    TextPanel_makeNextPageMark(self->panel, box);
    TextPanel *panel = self->panel;
    panel->step = step;
    panel->hurries = false;
    panel->unknown_234 = 0;
}

/* One step of a text with commands: carries out a command, shows the next letters, or waits for a button. Returns true when a
 * part has ended and the text goes on. */
bool TextLabel_stepCommand(TextLabel *self)
{
    TextName name;
    WordCopy word __attribute__((aligned(16)));
    TagAllocator allocator __attribute__((aligned(16)));
    TextName key;
    TextPanel *panel = self->panel;
    switch (panel->step) {
    case TEXT_STEP_COMMAND: {
        TextCommand **end = panel->commands.last;
        if (panel->command == end) {
            beginWait(self, TEXT_STEP_END);
            break;
        }
        TextCommand *command = *panel->command;
        CRichTextElement_onReached(command);
        switch (command->type) {
        case TEXT_COMMAND_LETTERS: {
            TextPanel *text = self->panel;
            text->step = TEXT_STEP_LETTERS;
            text->letter = 0;
            s128 start = nextBox(text);
            s32 *first = text->reading.first;
            s32 *last = text->reading.last;
            text->wordStart = start;
            text->readingLetter = 0;
            HandleList_erase(&text->reading, Place<s32>(first), Place<s32>(last));
            break;
        }
        case TEXT_COMMAND_BLINK:
            self->panel->style.blinks = true;
            TextLabel_nextCommand(self);
            break;
        case TEXT_COMMAND_COLOR: {
            TextPanel *text = self->panel;
            Color color = command->color;
            if (!text->style.colorChanged) {
                text->style.colorChanged = 1;
                text->style.savedColor = text->style.color;
            }
            text->style.color = color;
            /* fall through */
        }
        case TEXT_COMMAND_5:
            TextLabel_nextCommand(self);
            break;
        case TEXT_COMMAND_FACE:
            if (textTagHandler) {
                Octaword_fromText(&name, copyWord(word, command));
                TextFaceListener_onFace(textTagHandler, name);
                destroyWord(word, allocator);
            }
            if (!self->panel->quiet) {
                static const NameText faceAppears = {"COM3_NSYS_Window_Insert"};
                name = nameOf(faceAppears);
                sound_play(name);
            }
            TextLabel_nextCommand(self);
            break;
        case TEXT_COMMAND_TAG: {
            name = self->panel->listener;
            tags_prepare(name);
            s32 isDone = tags_handle(copyWord(word, command));
            destroyWord(word, allocator);
            if (!isDone)
                return false;
            tags_getResult(&name);
            static const NameText stopTag = {"tagstop"};
            const TextName *stop = &nameOf(stopTag);
            s128 lo = stop->lo;
            s128 hi;
            /* matching device: load the upper quadword through a separate base register and keep both halves live. */
            asm("lq %0,16(%1)" : "=&r"(hi) : "r"(stop), "m"(stop->hi));
            asm("" : "+r"(lo), "+r"(hi) : "r"(stop));
            key.lo = lo;
            key.hi = hi;
            if (isSameText(name, key)) {
                beginWait(self, TEXT_STEP_WAIT);
                return false;
            }
            ButtonPicture *picture = (ButtonPicture *)buttonPicture_get();
            if (picture->isWanted) {
                TextLabel_addLetter(self, picture->code, false);
                picture->isWanted = 0;
            }
            TextLabel_nextCommand(self);
            break;
        }
        case TEXT_COMMAND_3DC:
            if (textTagHandler) {
                Octaword_fromText(&name, copyWord(word, command));
                TextFaceListener_on3dc(textTagHandler, name);
                destroyWord(word, allocator);
            }
            TextLabel_nextCommand(self);
            break;
        case TEXT_COMMAND_READING:
            self->panel->step = TEXT_STEP_READING;
            self->panel->letter = 0;
            break;
        }
        break;
    }
    case TEXT_STEP_LETTERS: {
        s32 count = (s32)panel->style.rate;
        for (s32 i = 0; i < count; ++i) {
            if (self->panel->canHurry && !self->panel->ignoresButtons && textButtons_isHurryPressed())
                self->panel->hurries = true;
            TextPanel *text = self->panel;
            u16 letter = (*text->text)[text->letter];
            if (!letter) {
                /* The word has ended: the reading needs its middle. */
                text->wordEnd = nextBox(text);
                f32 width = simd_getX(text->wordEnd) - simd_getX(text->wordStart);
                width -= text->style.spacing * text->style.sizeX * text->style.scaleX;
                text->wordMiddle = simd_getX(text->wordStart) + width * 0.5f;
                TextLabel_endLetters(self);
                self->panel->step = TEXT_STEP_COMMAND;
                return false;
            }
            TextLabel_addLetter(self, letter, false);
            ++self->panel->column;
        }
        break;
    }
    case TEXT_STEP_READING: {
        for (;;) {
            TextPanel *text = self->panel;
            u16 letter = (*text->nextReading)[text->letter];
            if (!letter)
                break;
            TextLabel_addLetter(self, letter, true);
        }
        TextLabel_endReading(self);
        self->panel->step = TEXT_STEP_COMMAND;
        break;
    }
    case TEXT_STEP_END: {
        clearPage(panel);
        TextPanel *waiting = self->panel;
        waiting->hurries = false;
        if (waiting->stays)
            return false;
        TextPanel_updateNextPageMark(waiting);
        s32 voiceEnded = 0;
        if (self->panel->followsVoice) {
            static const NameText voiceHandler = {"SoundStream"};
            key = nameOf(voiceHandler);
            void *voice = tags_findHandler(key);
            if (voice)
                voiceEnded = !TagHandler_isBusy(voice);
        }
        s32 pressed = textButtons_isNextPagePressed();
        TextPanel *next = self->panel;
        if (next->ignoresButtons)
            pressed = 0;
        if (!pressed && !next->goesOn && !voiceEnded)
            return false;
        next->goesOn = false;
        deleteNextPageMark(next);
        if (!self->panel->quiet) {
            static const NameText pageEnds = {"COM2_SYS_OK2"};
            key = nameOf(pageEnds);
            sound_play(key);
        }
        return true;
    }
    case TEXT_STEP_WAIT:
        panel->hurries = false;
        if (panel->stays)
            return false;
        TextPanel_updateNextPageMark(panel);
        if (textButtons_isGoOnPressed()) {
            deleteNextPageMark(self->panel);
            if (!self->panel->quiet) {
                static const NameText waitEnds = {"COM2_SYS_OK2"};
                key = nameOf(waitEnds);
                sound_play(key);
            }
            TextLabel_nextCommand(self);
        }
        break;
    }
    return false;
}

/* Fades out the letters and goes on with the next part of the document. */
void TextLabel_nextPart(TextLabel *self)
{
    TextPanel_dismissLetters(self->panel);
    TextPanel *panel = self->panel;
    f32 zero = 0.0f;
    u32 part = panel->part;
    /* matching device: the empty statements from here on fix the order of the stores. */
    asm volatile("" : : "f"(zero), "r"(part));
    panel->style.dx = zero;
    part++;
    asm volatile("" : "+r"(part) : "m"(panel->style.dx));
    panel->column = 0;
    asm volatile("" : : "m"(panel->column));
    panel->part = part;
    asm volatile("" : : "m"(panel->part));
    panel->style.dy = zero;
    asm volatile("" : : "m"(panel->style.dy));
    panel->state = TEXT_BEGINS_PART;
}

/* --- Labels: the frame ----------------------------------------------------------------------------------------------------- */

/* One step of a text with commands: begins its next part, shows it, or counts the frames after the last part. */
void TextLabel_stepParts(TextLabel *self)
{
    TextPanel *panel = self->panel;
    switch (panel->state) {
    case TEXT_BEGINS_PART:
        if (panel->style.source == TEXT_FROM_DOCUMENT) {
            DocumentParts *parts = ((TextDocument *)SHandle_h2p(panel->document))->parts;
            if (panel->part < (u32)(parts->last - parts->first)) {
                TextLabel_beginPart(self, self->panel->part);
                self->panel->state = TEXT_SHOWS_PART;
            } else {
                self->panel->state = TEXT_SHOWN;
            }
        } else if (panel->style.source == TEXT_FROM_FILE) {
            if (panel->part < panel->partCount) {
                TextLabel_beginPart(self, panel->part);
                self->panel->state = TEXT_SHOWS_PART;
            } else {
                panel->state = TEXT_SHOWN;
            }
        }
        break;
    case TEXT_SHOWS_PART:
        do {
            if (TextLabel_stepCommand(self))
                TextLabel_nextPart(self);
        } while (self->panel->hurries);
        break;
    case TEXT_SHOWN:
        panel->ended = true;
        ++self->framesAfterEnd;
        break;
    }
}

/* The text goes on, as if the button for the next page had been pressed. */
void TextLabel_goOn(TextLabel *self)
{
    self->panel->goesOn = 1;
}

void TextLabel_ignoreButtons(TextLabel *self)
{
    self->panel->ignoresButtons = 1;
}

/* One step of a text without commands: its next letter. */
void TextLabel_stepPlain(TextLabel *self)
{
    TextPanel *panel = self->panel;
    u16 letter;

    switch (panel->state) {
    case TEXT_BEGINS_PART:
        TextLabel_beginPart(self, panel->part);
        self->panel->state = TEXT_SHOWS_PART;
        break;
    case TEXT_SHOWS_PART:
        letter = panel->plain[panel->letter];
        if (letter != 0) {
            TextLabel_addLetter(self, letter, 0);
            return;
        }
        TextLabel_endLetters(self);
        self->panel->state = TEXT_SHOWN;
        break;
    case TEXT_SHOWN:
        break;
    }
}

/* Is the text a plain row of letters, without commands? */
#ifdef VERSION_SCPS_15096
#define IS_PLAIN(source) ((source) == TEXT_FROM_UTF8)
#else
#define IS_PLAIN(source) ((source) == TEXT_FROM_UTF8 || (source) == TEXT_FROM_WIDE)
#endif

/* An iterator of the list of tints. Unlike Place it is copied by i++. */
struct TintPlace {
    TextTint **item;

    TintPlace() : item(0) {}
    TintPlace(TextTint **const &item) : item(item) {}
    TextTint *&operator*() const { return *item; }
    TintPlace operator++(int) { return TintPlace(item++); }
    TextTint **const &base() const { return item; }
    bool operator!=(const TintPlace &other) const { return base() != other.base(); }
};

static inline TintPlace firstOf(const TintList &list) { return TintPlace(list.first); }
static inline TintPlace endOf(const TintList &list) { return TintPlace(list.last); }

/* The label in each frame: takes the due steps, then updates the tints and the letters. */
void TextLabel_update(TextLabel *self)
{
    TextPanel *panel = self->panel;
    s32 steps = panel->stepsPerFrame;
    panel->frame++;
#ifdef VERSION_SCPS_15096
    /* matching device: keep the label in the argument register through the first load of the source. */
    s32 source = ((volatile TextPanel *)panel)->style.source;
    register TextLabel *arg asm("a0") = self;
    asm("" : "+r"(arg) : : "memory");
    self = arg;
#else
    panel->tintFrame++;
    panel->placeFrame++;
    s32 source = panel->style.source;
#endif
    if (source == TEXT_FROM_DOCUMENT || source == TEXT_FROM_FILE) {
        if (!panel->instant) {
            TextLabel_stepParts(self);
        } else {
            for (s32 i = 0; i < steps; i++) {
                TextLabel_stepParts(self);
                if (self->panel->moved) {
                    TextLabel_applyPlace(self);
                    self->panel->moved = false;
                }
            }
        }
    } else if (IS_PLAIN(panel->style.source)) {
        if (panel->state != TEXT_SHOWN) {
            for (s32 i = 0; i < steps; i++)
                TextLabel_stepPlain(self);
        }
    }
    TintPlace i;
    for (i = firstOf(self->panel->tints); i != endOf(self->panel->tints); i++)
        TextTint_update(*i);
    TintPlace j;
    for (j = firstOf(self->panel->shades); j != endOf(self->panel->shades); j++)
        TextTint_update(*j);
#ifndef VERSION_SCPS_15096
    if (self->panel->tintFrame < 60)
#endif
        TextPanel_tintLetters(self->panel);
    /* matching device: the call passes a second argument that the function does not have. */
    ((CentreLine *)TextLabel_centreLine)(self, 0);
    if (self->panel->moved) {
        TextLabel_applyPlace(self);
        self->panel->moved = false;
    }
}

/* Nothing: the letters draw themselves. */
void TextLabel_draw(TextLabel *self)
{
}

void TextLabel_end()
{
}

/* --- Labels: more settings ------------------------------------------------------------------------------------------------- */

/* The text does not go on after its last letter. */
void TextLabel_setStays(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->stays, on);
}

void TextLabel_setStepsPerFrame(TextLabel *self, s32 steps)
{
    self->panel->stepsPerFrame = steps;
}

void TextLabel_setCentred(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->style.centred, on);
}

/* Switches the sounds of the text off and returns the flag as it was. */
u8 TextLabel_mute(TextLabel *self)
{
    TextPanel *panel = self->panel;
    TextFlag quiet = panel->quiet;
    panel->quiet = 1;
    return quiet;
}

/* All letters come at once. */
void TextLabel_setInstant(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->instant, on);
}

void TextLabel_setFadesIn(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->fadesIn, on);
}

void TextLabel_makeYellow(TextLabel *self)
{
    self->panel->yellow = 1;
}

/* Sets the opacity and returns the last one. */
f32 TextLabel_setOpacity(TextLabel *self, f32 opacity)
{
    TextPanel *panel = self->panel;
    f32 last;
#ifndef VERSION_SCPS_15096
    if (opacity != panel->opacity)
        panel->tintFrame = 0;
    /* matching device: volatile, because the opacity is loaded again after the store of the frame. */
    last = *(volatile f32 *)&panel->opacity;
#else
    last = panel->opacity;
#endif
    panel->opacity = opacity;
    return last;
}

/* Gives the letters one of the ready-made looks. Other numbers are ignored. */
void TextLabel_setLook(TextLabel *self, s32 look)
{
    switch (look) {
    case TEXT_LOOK_RED:
        self->panel->look = look;
        break;
    case TEXT_LOOK_BLUE:
        self->panel->look = look;
        break;
    case TEXT_LOOK_OWN:
        self->panel->look = look;
        break;
    case TEXT_LOOK_WHITE:
        self->panel->look = look;
        break;
    case TEXT_LOOK_PLAIN:
        self->panel->look = look;
        break;
    }
}

/* --- Labels: the place ----------------------------------------------------------------------------------------------------- */

/* matching device: a class with a destructor. The clean-up of the vector follows the call, so it is no tail call. */
struct ScreenPlace {
    s128 v;

    ScreenPlace(f32 x, f32 y, f32 z, f32 w) { v = m2c_ee_vec4_bits(x, y, z, w); }
    ~ScreenPlace() {}
};

/* Puts a text at a place that is given in parts of the screen. */
void TextLabel_setScreenPlace(TextLabel *self, s128 place)
{
#ifdef VERSION_SCPS_15096
    TextLabel_setPlace(self, ScreenPlace(512.0f * getX(place), pictureHeight * getY(place), 0.0f, 0.0f).v);
#else
    TextLabel_setPlace(self, ScreenPlace(512.0f * getX(place), pictureHeight * getY(place), 0.0f, 0.0f).v, 1);
#endif
}

/* Moves the letters to the place that the text has been given. */
void TextLabel_applyPlace(TextLabel *self)
{
    TextPanel *panel = self->panel;
#ifndef VERSION_SCPS_15096
    if (panel->placeFrame >= 2)
        return;
#endif
    f32 x = getX(panel->place);
    f32 y = getY(panel->place);
    TextPanel_moveLetters(panel, x - panel->style.x, y - panel->style.y, panel->style.offsetX, panel->style.offsetY);
    TextPanel *moved = self->panel;
    moved->placeSumX += x;
    moved->placeSumY += y;
    moved->style.x = x;
    moved->style.y = y;
}

static inline bool isNear(s128 a, s128 b)
{
    f32 ax = getX(a);
    f32 bx = getX(b);
    /* matching device: an empty loop, where the original probably had a message for tests. It gives the order of the loads. */
    while (0) { }
    f32 limit = 0.01f;
    return __builtin_fabsf(ax - bx) < limit && __builtin_fabsf(getY(a) - getY(b)) < limit;
}

/* Puts a text at a place in pixels. Between the second frame and the frame settleFrame a text only moves if canMove is set.
 * Without "fitted" the place is one of a screen of 448 lines, and is changed for a European screen of 512 lines. A place that
 * is nearly the old one is ignored. The Japanese version does neither of the two. */
void TextLabel_setPlace(TextLabel *self, s128 place TEXT_FITTED_PARAMETER)
{
    TextPanel *panel = self->panel;
    if (panel->frame >= 2 && panel->frame < panel->settleFrame && !panel->canMove)
        return;
#ifdef VERSION_SCPS_15096
    panel->place = place;
    panel->moved = true;
#else
    if (!fitted && game_tvSystem == 1) {
        TextVector scale = (TextVector)vectorOf(1.0f, 1.1428571f, 1.0f, 1.0f);
        place = (s128)__builtin_mips5900_vmul(15, (TextVector)place, scale, scale);
    }
    if (!isNear(panel->place, place)) {
        panel->place = place;
        panel->moved = true;
        panel->placeFrame = 0;
    }
#endif
}

/* Sets the scale of the letters. A style with a name keeps its own. */
void TextLabel_setScale(TextLabel *self, s128 scale)
{
    if (TextStyle_hasName(&self->panel->style) == 0) {
        TextPanel *panel = self->panel;
        f32 y = getY(scale);
        f32 x = getX(scale);
        panel->style.sizeX = x;
        panel->style.sizeY = y;
    }
}

/* --- Files with texts ------------------------------------------------------------------------------------------------------ */

/* The index of a file: a map of the C++ library from the key of a text to its entry. */
struct IndexKey {
    char *letters;

    IndexKey() {}
    IndexKey(const IndexKey &other) { string_constructCopy((String *)this, *(const String *)&other); }
    bool operator<(const IndexKey &other) const { return string_compare(this, &other) < 0; }
};
/* A key that a function makes for itself. */
struct LocalKey : IndexKey {
    LocalKey(const char *text, const WordAllocator &a = WordAllocator()) { string_constructWithCString((String *)this, text, &a); }
    ~LocalKey()
    {
        WordAllocator a;
        string_Rep_M_dispose((StringMemory *)letters - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
} __attribute__((aligned(16)));

struct IndexPair;
void TextFileIndex_destroyPair(IndexPair *self) throw();
struct IndexPair {
    IndexKey key;
    TextFileEntry *entry;

    IndexPair(const IndexKey &key, TextFileEntry *const &entry) : key(key), entry(entry) {}
    ~IndexPair() { TextFileIndex_destroyPair(this); }
};
enum TreeColor { TREE_RED, TREE_BLACK };
struct IndexNode {
    TreeColor color;
    IndexNode *parent, *left, *right;
    IndexPair value;
};
struct IndexPlace;
void TextFileIndex_makeIterator(IndexPlace *self, IndexNode *node) throw();
void TextFileIndex_copyIterator(IndexPlace *self, const IndexPlace *other) throw();
void tree_incrementIterator(void *place);                                /* the next node of a tree */
struct IndexPlace {
    IndexNode *node;

    IndexPlace() {}
    IndexPlace(IndexNode *node) { TextFileIndex_makeIterator(this, node); }
    IndexPlace(IndexNode *node, bool) { this->node = node; }      /* the same in line */
    IndexPlace(const IndexPlace &other) { node = other.node; }
    IndexPlace(const IndexPlace &other, OutOfLine) { TextFileIndex_copyIterator(this, &other); }
    IndexPair &operator*() const { return node->value; }
    bool operator==(const IndexPlace &other) const { return node == other.node; }
};
struct SmallerKey {
    bool operator()(const IndexKey &a, const IndexKey &b) const { return a < b; }
    bool operator()(const u16 &a, const u16 &b) const { return a < b; }
};
struct TextFileIndex;
IndexPlace TextFileIndex_lowerBound(TextFileIndex *self, const IndexKey &key) throw();
IndexPlace TextFileIndex_insertNear(TextFileIndex *self, IndexPlace place, const IndexPair &value) throw();
struct TextFileIndex {
    IndexNode *head;
    u32 count;
    SmallerKey compare;

    IndexPlace end() { return IndexPlace(head); }
    SmallerKey comparison() const { return compare; }
    IndexPlace lowerBound(const IndexKey &key) { return TextFileIndex_lowerBound(this, key); }
    IndexPlace insert(IndexPlace place, const IndexPair &value)
    {
        return TextFileIndex_insertNear(this, IndexPlace(place, OutOfLine()), value);
    }
    /* The same two for TextFileIndex_get, where the compiler put the iterators in line. */
    IndexPlace plainEnd() { return IndexPlace(head, true); }
    IndexPlace insertHere(IndexPlace place, const IndexPair &value) { return TextFileIndex_insertNear(this, place, value); }
    TextFileEntry *&operator[](const IndexKey &key)
    {
        IndexPlace i = lowerBound(key);
        if (i == end() || comparison()(key, (*i).key))
            i = insert(i, IndexPair(key, (TextFileEntry *)0));
        return (*i).entry;
    }
};
static inline TextFileIndex &indexOf(TextFile *self) { return *(TextFileIndex *)&self->data->entries; }

/* Counts how often each key of the file occurs in a list, then has the list closed. */
s32 TextKeyList_add(void *list, const TextName &key) throw();
s32 TextKeyList_sort(void *list) throw();
TextName nameFromText(const char *text) throw() asm("Octaword_fromText");

/* An iterator that goes through the index. As in the library its base class does not know the type of the nodes. */
struct TreeLink;
struct TreePlace {
    TreeLink *node;
    void next() { tree_incrementIterator(this); }
};
struct IndexWalk : TreePlace {
    IndexWalk(IndexNode *node) { this->node = (TreeLink *)node; }
    IndexWalk(const IndexWalk &other) { node = other.node; }
    IndexNode *operator->() const { return (IndexNode *)node; }
    IndexWalk &operator++() { next(); return *this; }
};
static inline bool isOther(const TreePlace &a, const TreePlace &b) { return a.node != b.node; }

/* Enters the keys of all texts into a list of names. */
void TextFile_listKeys(TextFile *self, void *list)
{
    for (IndexWalk i(indexOf(self).head->left); isOther(i, IndexWalk(indexOf(self).head)); ++i)
        TextKeyList_add(list, nameFromText(endedText((String *)&i->value.key)));
    TextKeyList_sort(list);
}

char *strncpy(char *, const char *, u32);
String &string_append(void *self, const void *other);           /* appends a string */

/* Joins the pieces of the first part of a text and copies them to the buffer of the caller, without its commands. */
void TextFile_copyText(TextFile *self, const char *key, char *out, s32 size)
{
    BareString all;
    {
        NoAllocator a;
        all.letters = D_00772900.share();
        allocator_destruct_Char(&a);
    }
    TextFilePart *part = TextFile_getPart(self, key, 0);
    if (part) {
        TextFileCommand *command = (TextFileCommand *)(self->data->header->commands + part->commands);
        for (u32 i = 0; i < part->commandCount; ++i, ++command) {
            if (command->type == TEXT_COMMAND_LETTERS) {
                NoAllocator a;
                BareString piece;
                piece.create(self->data->header->strings + command->value, a);
                string_append(&all, &piece);
                piece.destroy();
            }
        }
        strncpy(out, ((String *)&all)->c_str(), size - 1);
    } else {
        strncpy(out, "", size - 1);
    }
    all.destroy();
}

/* Enters all texts of the file into its index. The two inner loops do nothing: the original probably had messages there. */
void TextFile_buildIndex(TextFile *self)
{
    u32 i;
    TextFileEntry *entry = self->data->header->entries;
    for (i = 0; i < self->data->header->entryCount; i++, entry++) {
        TextFilePart *part = (TextFilePart *)(self->data->header->parts + entry->parts);
        indexOf(self)[LocalKey(entry->key)] = entry;
        for (u32 j = 0; j < entry->partCount; j++, part++) {
            for (u32 k = 0; k < part->commandCount; k++) {
            }
        }
    }
}

struct IndexFound { void *node; };
void TextFileIndex_find(IndexFound *out, void *index, const void *key);
TextFileEntry *&TextFileIndex_get(void *index, const void *key);

static inline void releaseKey(char **key, void *allocator)
{
    string_Rep_M_dispose((StringMemory *)*key - 1, allocator);
    allocator_destruct_Char(allocator);
    allocator_destruct_base_Char(key);
}

/* The text with this key, or 0. */
TextFileEntry *TextFile_find(TextFile *self, const char *key)
{
    /* matching device: the four variables in one structure, which gives their places on the stack. */
    struct {
        char *key;
        u8 unused04[12];
        char allocator;
        u8 unused11[15];
        IndexFound found;
        u8 unused24[12];
        IndexFound end;
    } local;
    void *allocator = &local.allocator;
    string_constructWithCString((String *)&local.key, key, allocator);
    TextFileIndex_find(&local.found, &self->data->entries, &local.key);
    TextFileData *data = self->data;
    /* matching device: prepare both arguments of the second search before comparing the iterators. */
    register char **name asm("a1") = &local.key;
    local.end.node = data->entries;
    register void **index asm("a0") = &data->entries;
    if (local.found.node != local.end.node) {
        asm("" : "+r"(index), "+r"(name));
        TextFileEntry *entry = TextFileIndex_get(index, name);
        releaseKey(&local.key, allocator);
        return entry;
    }
    releaseKey(&local.key, allocator);
    return 0;
}

u32 TextFile_getPartCount(TextFile *self, const char *key)
{
    return TextFile_find(self, key)->partCount;
}

/* The part of a text with this number, or 0. */
TextFilePart *TextFile_getPart(TextFile *self, const char *key, u32 part)
{
    if (part < TextFile_getPartCount(self, key)) {
        TextFileEntry *entry = TextFile_find(self, key);
        return (TextFilePart *)(self->data->header->parts + entry->parts) + part;
    }
    return 0;
}

TextFileCommand *TextFile_getCommands(TextFile *self, TextFilePart *part)
{
    TextFileHeader *header = self->data->header;
    return (TextFileCommand *)((char *)header + header->commandsOffset + part->commands);
}

char *TextFile_getString(TextFile *self, TextFileCommand *command)
{
    TextFileHeader *header = self->data->header;
    return (char *)header + header->stringsOffset + command->value;
}

/* Turns the positions in the head of the file into addresses and makes the index. */
void TextFile_relocate(TextFile *self)
{
    TextFileData *data = self->data;
    TextFileHeader *header = (TextFileHeader *)data->file;
    data->header = header;
    header->entries = (TextFileEntry *)((s32)header + header->entriesOffset);
    header->parts = (u8 *)((s32)header + header->partsOffset);
    header->commands = (u8 *)((s32)header + header->commandsOffset);
    header->strings = (char *)((s32)header + header->stringsOffset);
    TextFile_buildIndex(self);
}

void TextFileIndex_construct(void *self) throw();

}

/* Memory for the nodes of the index. */
struct IndexMemory {
    static void *allocate(u32 size)
    {
        void *memory = malloc(size);
        if (0 == memory)
            memory = malloc_alloc_oom_malloc(size);
        return memory;
    }
};

/* The allocator of a string, with its destructor. */
struct EndedAllocator : Allocator {
    EndedAllocator() throw() {}
    EndedAllocator(const EndedAllocator &) throw() {}
    ~EndedAllocator() throw() { allocator_destruct_Char(this); }
};

struct KeyHolder {
    char *letters;

    KeyHolder(char *letters, const EndedAllocator &a) { string_Alloc_hider_construct(this, letters, &a); }
};
template <class T> struct Smaller { bool operator()(const T &a, const T &b) const { return a < b; } };
struct FileName {
    KeyHolder holder;

    FileName() : holder(D_00772900.share(), EndedAllocator()) {}
    StringMemory *memory() const { return (StringMemory *)holder.letters - 1; }
    u32 size() const { return memory()->length; }
    char *letters() const { return holder.letters; }
    /* std::string::assign. */
    void assign(const char *text, u32 length)
    {
        if (length > D_0072BFB0)
            std_throw_length_error("basic_string::assign");
        if (memory()->otherUsers > 0 || Smaller<const char *>()(text, letters())
            || Smaller<const char *>()(letters() + size(), text)) {
            string_M_replace_safe_constCharRange((String *)this, letters(), letters() + size(), text, text + length);
            return;
        }
        u32 place = text - letters();
        place >= length ? memcpy(letters(), text, length) : place ? memmove(letters(), text, length) : 0;
        memory()->length = length;
        letters()[length] = D_0072BFB4;
    }
};

/* The empty index with its first node. */
struct NodeAllocator { NodeAllocator() throw() {} NodeAllocator(const NodeAllocator &) throw() {} };
struct IndexTreeMemory {
    IndexNode *head;

    IndexTreeMemory(const NodeAllocator &) : head(0) {}
    IndexNode *getNode() { return (IndexNode *)IndexMemory::allocate(sizeof(IndexNode)); }
};
struct IndexTreeBase : IndexTreeMemory {
    IndexTreeBase(const NodeAllocator &a) : IndexTreeMemory(a) { this->head = this->getNode(); }
};
struct NoCompare {};
struct EmptyIndex : IndexTreeBase {
    void *count;                /* matching device: a pointer, so that its store stays in front of the next ones */
    NoCompare compare;

    EmptyIndex(const NoCompare &compare, const NodeAllocator &a) : IndexTreeBase(a), count(0), compare(compare) { clear(); }
    void clear()
    {
        this->head->color = TREE_RED;
        this->head->parent = 0;
        this->head->left = this->head;
        this->head->right = this->head;
    }
};
struct EmptyIndexMap {
    EmptyIndex tree;

    EmptyIndexMap() : tree(NoCompare(), NodeAllocator()) {}
};
struct EmptyIndexCall {
    s32 words[3];

    EmptyIndexCall() { TextFileIndex_construct(this); }
};

/* The members of TextFileData with their constructors. */
template <class Index>
struct NewFileData {
    void *file;
    void *size;
    FileName name;
    s32 header;
    Index index;
    bool isNamed;

    NewFileData() : header(0) {}
    static void *operator new(u32 size) { return _Znwj(size); }
};

extern "C" {

/* Constructor. The file stays where it is in memory. The compiler wrote it twice, with more code in line in the first copy. */
void TextFile_construct_base(TextFile *self, void *file, s32 size, const char *name)
{
    typedef NewFileData<EmptyIndexMap> Data;
    CTask_construct_base(self, SHandle_none());
    self->table = TextFile_vtable;
    Data *data = new Data;
    data->size = (void *)size;
    data->file = file;
    data->isNamed = 0;
    self->data = (TextFileData *)data;
    data->name.assign(name, strlen(name));
    TextFile_relocate(self);
}

void TextFile_construct(TextFile *self, void *file, s32 size, const char *name)
{
    typedef NewFileData<EmptyIndexCall> Data;
    CTask_construct_base(self, SHandle_none());
    self->table = TextFile_vtable;
    Data *data = new Data;
    data->size = (void *)size;
    data->file = file;
    self->data = (TextFileData *)data;
    data->isNamed = 0;
    string_assignCharsN((String *)&data->name, name, strlen(name));
    TextFile_relocate(self);
}

void TextFileIndex_destruct(void *self);

/* Destructor of TextFileData: the index, then the name. The memory of the file itself belongs to others. */
static inline void deleteFileData(TextFileData *data)
{
    void *name = &data->name;
    if (data) {
        NoAllocator a;
        TextFileIndex_destruct(&data->entries);
        string_Rep_M_dispose((StringMemory *)data->name - 1, &a);
        allocator_destruct_Char(&a);
        string_Alloc_hider_destruct(name);
        _ZdlPv(data);
    }
}

/* matching device: a base class whose destructor ends the function, so that the last call is no jump. */
struct FileTask {
    TEXT_TASK_MEMBERS
    TextFileData *data;

    ~FileTask()
    {
        table = TextFile_vtable;
        deleteFileData(data);
        CTask_destruct_base(this);
    }
};

void TextFile_destruct_base(TextFile *self)
{
    ((FileTask *)self)->~FileTask();
}

void TextFile_destruct(TextFile *self)
{
    ((FileTask *)self)->~FileTask();
}

void TextFile_delete(TextFile *self)
{
    ((FileTask *)self)->~FileTask();
    _ZdlPv(self);
}

void TextFile_begin(TextFile *self)
{
}

/* In its first frame the task gets its name in the tree; then it is paused. */
void TextFile_update(TextFile *self)
{
    TextFileData *data = self->data;
    if (data->isNamed == 0) {
        CTask_setName(self, ((String *)&data->name)->c_str());
        self->data->isNamed = 1;
        CTask_pause(self);
    }
}

void TextFile_draw(TextFile *self)
{
}

void TextFile_end()
{
}

/* Empty function that nothing calls; its purpose is no longer visible. */
void TextFile_unusedEmptyFirst()
{
}

/* Empty function that nothing calls; its purpose is no longer visible. */
void TextFile_unusedEmptySecond()
{
}

/* --- What the menus use ---------------------------------------------------------------------------------------------------- */

/* A handle with an empty destructor.
 * matching device: the clean-up that it still needs keeps the last call from becoming a jump. */
struct TaskHandle {
    s32 handle;

    TaskHandle(s32 handle) : handle(handle) {}
    ~TaskHandle() {}
};

struct NewTextFile : TextFile {
    NewTextFile(void *file, s32 size, const char *name) throw() { TextFile_construct(this, file, size, name); }
    static void *operator new(u32 size) { return _Znwj(size); }
};

/* The tasks "RichDocument/BinStaticData", below which the files are. */
static inline s32 folderOfFiles()
{
    return CTask_getFolder(SHandle_h2p(CTask_getFolder(SHandle_h2p(tasks_getRoot()), "RichDocument")), "BinStaticData");
}

/* Enters a file with texts under a name, unless there is one of that name already. */
void text_addFile(void *file, s32 size, const char *name, s32 unknown)
{
    D_0063F910 = unknown;
    if ((u8)SHandle_isAlive(CTask_findChild(SHandle_h2p(folderOfFiles()), name)))
        return;
    TaskHandle folder(folderOfFiles());
    TextFile *added = new NewTextFile(file, size, name);
    CTask_AddTask(SHandle_h2p(folder.handle), added);
}

/* Gets the same arguments as text_addFile, but does nothing. */
void text_ignoreXmlFile()
{
}

TextString joinStrings(const TextString &a, const TextString &b) throw() asm("string_concat");     /* joins two strings */

/* The task with this path, or none. */
static inline s32 taskAt(const TextString &path)
{
    return CTask_findPathString(SHandle_h2p(tasks_getRoot()), path);
}

/* Removes the file, or the document of the older form, with this name. */
void text_removeFile(const char *name)
{
    {
        TextString path = joinStrings(TextString("RichDocument/BinStaticData/"), TextString(name));
        s32 file = taskAt(path);
        if ((u8)SHandle_isAlive(file)) {
            CTask_kill(SHandle_h2p(file));
            return;
        }
    }
    TextString path = joinStrings(TextString("RichDocument/StaticData/"), TextString(name));
    s32 file = taskAt(path);
    if (!(u8)SHandle_isAlive(file))
        return;
    CTask_kill(SHandle_h2p(file));
}

/* How far letters with an entrance (LetterStyle::entrance) are on their way: 1 is their own place. Only the start of the text
 * system sets it, once, to 0.75; the letters do not move on from there. */
void text_setEntranceRatio(f32 ratio)
{
    textEntranceRatio = ratio;
}

f32 text_getEntranceRatio()
{
    return textEntranceRatio;
}

/* Is there a text with this key in the file? */
s32 text_exists(const char *file, const char *key)
{
    TextString path = joinStrings(TextString("RichDocument/BinStaticData/"), TextString(file));
    s32 task = taskAt(path);
    if (!(u8)SHandle_isAlive(task))
        return 0;
    if (TextFile_find(fileOf(task), key)) {
        return 1;
    } else {
        return 0;
    }
}

/* Copies the first part of a text to a buffer. */
void text_copy(const char *file, const char *key, char *out, s32 size)
{
    TextString path = joinStrings(TextString("RichDocument/BinStaticData/"), TextString(file));
    s32 task = taskAt(path);
    if ((u8)SHandle_isAlive(task)) {
        TextFile_copyText(fileOf(task), key, out, size);
        return;
    }
    *out = 0;
}

/* Enters the keys of all texts of a file into a list of names. */
void text_listKeys(const char *file, void *list)
{
    TextString path = joinStrings(TextString("RichDocument/BinStaticData/"), TextString(file));
    s32 task = taskAt(path);
    if (!(u8)SHandle_isAlive(task))
        return;
    TextFile_listKeys(fileOf(task), list);
}

/* matching device: the two functions get the address of the name; as a parameter by value it would be copied once more. */
void constructStyle(TextStyle *self, const TextName *name) throw() asm("TextStyle_construct");
s32 createFromFile(const char *file, const char *key, const TextName *style) throw() asm("text_createFromFile");

struct NewTextLabel : TextLabel {
    static void *operator new(u32 size) { return _Znwj(size); }
};

/* The task below which the labels of one file or group are: "RichDocument", then "DynamicData", then the name. */
static inline s32 folderOfLabels(const char *name)
{
    s32 documents = CTask_getFolder(SHandle_h2p(tasks_getRoot()), "RichDocument");
    s32 labels = CTask_getFolder(SHandle_h2p(documents), "DynamicData");
    return CTask_getFolder(SHandle_h2p(labels), name);
}

/* Makes a label for the text with this key in a file. */
s32 text_createFromFile(const char *file, const char *key, TextName styleName)
{
    TextString path = joinStrings(TextString("RichDocument/BinStaticData/"), TextString(file));
    s32 task = taskAt(path);
    if ((u8)SHandle_isAlive(task) && TextFile_find(fileOf(task), key)) {
        s32 folder = folderOfLabels(file);
        TextStyle style;
        constructStyle(&style, &styleName);
        TextStyle_load(&style, styleName);
        style.source = TEXT_FROM_FILE;
        style.file = task;
        void *parent = SHandle_h2p(folder);
        TextLabel *label = new NewTextLabel;
        TextLabel_construct(label, file, key, &style);
        s32 handle = CTask_AddTask(parent, label);
        CTask_setSubname(SHandle_h2p(handle), key);
        return handle;
    }
    return SHandle_none();
}

/* Makes a label for the text with this key in a file. Without such a text the handle is an empty one: the code behind it would
 * make a label for a document, but text_exists makes the same test as text_createFromFile. */
s32 text_create(const char *file, const char *key, TextName styleName)
{
    s32 handle;
    if (strlen(key) == 0) {
        handle = SHandle_none();
    } else {
        handle = createFromFile(file, key, &styleName);
        if (!(u8)SHandle_isAlive(handle)) {
            if (!text_exists(file, key)) {
                handle = SHandle_none();
            } else {
                s32 folder = folderOfLabels(file);
                SHandle_trace(folder, "");
                TextStyle style;
                constructStyle(&style, &styleName);
                TextStyle_load(&style, styleName);
                TextLabel *label = new NewTextLabel;
                TextLabel_construct(label, file, key, &style);
                handle = CTask_AddTask(SHandle_h2p(folder), label);
                CTask_setSubname(SHandle_h2p(handle), key);
            }
        }
    }
    return handle;
}

/* Makes a label for a text that is given as UTF-8. The label gets the name "utf8_" with a number. */
s32 text_createUtf8(const char *group, const char *text)
{
    s32 folder = folderOfLabels(group);
    SHandle_trace(folder, "");
    char name[64];
    sprintf(name, "utf8_%d", textUtf8Count++);
    TextStyle style;
    TextName none;
    none.lo = 0;
    none.hi = 0;
    constructStyle(&style, &none);
    style.source = TEXT_FROM_UTF8;
    TextLabel *label = new NewTextLabel;
    TextLabel_construct(label, group, name, &style);
    s32 handle = CTask_AddTask(SHandle_h2p(folder), label);
    TextLabel_setUtf8Text(labelOf(handle), text);
    CTask_setSubname(SHandle_h2p(handle), name);
    return handle;
}

#ifndef VERSION_SCPS_15096
/* Makes a label for a text that is given with 16 bits for a letter. */
s32 text_createWide(const char *group, const u16 *text)
{
    s32 folder = folderOfLabels(group);
    SHandle_trace(folder, "");
    char name[64];
    sprintf(name, "unicode_%d", textWideCount++);
    TextStyle style;
    TextName none;
    none.lo = 0;
    none.hi = 0;
    constructStyle(&style, &none);
    style.source = TEXT_FROM_WIDE;
    TextLabel *label = new NewTextLabel;
    TextLabel_construct(label, group, name, &style);
    s32 handle = CTask_AddTask(SHandle_h2p(folder), label);
    TextLabel_setWideText(labelOf(handle), (u16 *)text);
    CTask_setSubname(SHandle_h2p(handle), name);
    return handle;
}
#endif

}

/* Joins a string and a text. */
static inline TextString operator+(const TextString &a, const char *text)
{
    TextString joined;
    string_constructCopy((String *)&joined, a);
    string_appendCharsN((String *)&joined, text, strlen(text));
    return joined;
}

extern "C" {

/* The handle of a document of the older form. */
s32 text_findDocument(const char *file, const char *key)
{
#ifdef VERSION_SCPS_15096
    TextString path = joinStrings(joinStrings(joinStrings(TextString("RichDocument/StaticData/"), TextString(file)),
                                                   TextString("/")), TextString(key));
#else
    TextString path = joinStrings(joinStrings(TextString("RichDocument/StaticData/"), TextString(file)) + "/",
                                     TextString(key));
#endif
    s32 document = taskAt(path);
    SHandle_isAlive(document);
    return document;
}

}

/* --- Code of the C++ library for the types of this file ----------------------------------------------------------------------
 *
 * From here on most functions are what the compiler made from the templates of the library (GCC 3.2) for the vectors and maps
 * above. They have no counterpart in the original source. The bodies keep the shape of the library: a vector takes memory for
 * twice as many items when it is full, and an insertion near a place tries that place first. */

struct Memory {
    static void *allocate(u32 size) { return IndexMemory::allocate(size); }
    template <class T> static T *items(u32 count) { return 0 == count ? 0 : (T *)allocate(count * sizeof(T)); }
    template <class T> static void release(T *first, u32 count) { if (0 != count) free(first); }
};

template <class T> inline T *copyItems(const T *first, const T *last, T *out)
{
    memmove(out, first, sizeof(T) * (last - first));
    return out + (last - first);
}
template <class T> inline T *copyBackward(const T *first, const T *last, T *end)
{
    const s32 count = last - first;
    memmove(end - count, first, sizeof(T) * count);
    return end - count;
}
template <class T> inline Place<T> copyPlaces(Place<T> first, Place<T> last, Place<T> out)
{
    return Place<T>(copyItems(first.base(), last.base(), out.base()));
}
template <class T> inline Place<T> copyPlacesBackward(Place<T> first, Place<T> last, Place<T> end)
{
    return Place<T>(copyBackward(first.base(), last.base(), end.base()));
}

/* std::vector::_M_insert_aux for a list of pointers. */
#define INSERT_ITEM(Item)                                                                                              \
{                                                                                                                      \
    if (self->last != self->limit) {                                                                                   \
        new (self->last) Item(*(self->last - 1));                                                                      \
        ++self->last;                                                                                                  \
        Item copy = value;                                                                                             \
        copyPlacesBackward(place, Place<Item>(self->last - 2), Place<Item>(self->last - 1));                           \
        *place.base() = copy;                                                                                          \
    } else {                                                                                                           \
        const u32 oldSize = u32(self->last - self->first);                                                             \
        const u32 size = oldSize != 0 ? 2 * oldSize : 1;                                                               \
        Place<Item> first(Memory::items<Item>(size));                                                                  \
        Place<Item> last(first);                                                                                       \
        last = copyPlaces(Place<Item>(self->first), place, first);                                                     \
        new (last.base()) Item(value);                                                                                 \
        ++last;                                                                                                        \
        last = copyPlaces(place, Place<Item>(self->last), last);                                                       \
        Memory::release(self->first, self->limit - self->first);                                                       \
        self->first = first.base();                                                                                    \
        self->last = last.base();                                                                                      \
        self->limit = first.base() + size;                                                                             \
    }                                                                                                                  \
}

/* The maps: trees of nodes in the order of their keys. The head is no node; its parent is the root, its left and right are the
 * first and the last node. */
template <class Item> struct InsertResult {
    Item place;
    bool isNew;

    InsertResult(const Item &place, const bool &isNew) : place(place), isNew(isNew) {}
};

static inline bool comesBefore(const IndexKey &a, const IndexKey &b) { return string_compare(&a, &b) < 0; }
static inline const IndexKey &keyOf(const IndexPair &value) { return value.key; }
#ifndef VERSION_SCPS_15096
static inline bool comesBefore(const u16 &a, const u16 &b) { return a < b; }
static inline const u16 &keyOf(const LetterWidth &value) { return value.letter; }
#endif

extern "C" {
void _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(void *place) throw();                        /* the node before this one */
void tree_rebalance(void *node, void *&root) throw();            /* balances the tree after an insertion */
}

/* The first node that is not before the key. */
template <class Item, class Tree, class Node, class Key>
static inline Item lowerBound(Tree *self, Node *candidate, const Key &key)
{
    Node *node = candidate->parent;
    while (node != 0)
        if (!comesBefore(keyOf(node->value), key))
            candidate = node, node = node->left;
        else
            node = node->right;
    return Item(candidate, true);
}

/* The node with the key, or the head. */
#define FIND_KEY(Item, Node, key)                                                                                      \
{                                                                                                                      \
    Node *candidate = self->head;                                                                                      \
    Node *node = self->head->parent;                                                                                   \
    while (node != 0) {                                                                                                \
        if (!comesBefore(keyOf(node->value), key)) {                                                                      \
            candidate = node;                                                                                          \
            node = node->left;                                                                                         \
        } else {                                                                                                       \
            node = node->right;                                                                                        \
        }                                                                                                              \
    }                                                                                                                  \
    Item found = Item(candidate, true);                                                                                \
    return (found == Item(self->head, true) || comesBefore(key, keyOf(found.node->value))) ? Item(self->head, true) : found; \
}

/* Inserts a value and tries a place first. */
#define INSERT_NEAR(Item, Node, insertNode, insert)                                                                    \
{                                                                                                                      \
    if (place.node == self->head->left) {                                                                              \
        if (self->count > 0 && comesBefore(keyOf(value), keyOf(place.node->value)))                                       \
            return insertNode(self, place.node, place.node, value);                                                    \
        else                                                                                                           \
            return insert(self, value).place;                                                                          \
    } else if (place.node == self->head) {                                                                             \
        if (comesBefore(keyOf(self->head->right->value), keyOf(value)))                                                   \
            return insertNode(self, 0, self->head->right, value);                                                      \
        else                                                                                                           \
            return insert(self, value).place;                                                                          \
    } else {                                                                                                           \
        Item before = place;                                                                                           \
        _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(&before);                                                                                        \
        bool fits;                                                                                                     \
        if ((fits = (comesBefore(keyOf(before.node->value), keyOf(value)) && comesBefore(keyOf(value), keyOf(place.node->value))))) { \
            if (before.node->right == 0)                                                                               \
                return insertNode(self, 0, before.node, value);                                                        \
            else                                                                                                       \
                return insertNode(self, place.node, place.node, value);                                                \
        } else {                                                                                                       \
            return insert(self, value).place;                                                                          \
        }                                                                                                              \
    }                                                                                                                  \
}

/* Inserts a value unless its key is there already. */
#define INSERT_VALUE(Item, Node, insertNode)                                                                           \
{                                                                                                                      \
    Node *above = self->head;                                                                                          \
    Node *node = above->parent;                                                                                        \
    bool isLeft = true;                                                                                                \
    while (node != 0) {                                                                                                \
        above = node;                                                                                                  \
        isLeft = SmallerKey()(keyOf(value), keyOf(node->value));                                                           \
        node = isLeft ? node->left : node->right;                                                                      \
    }                                                                                                                  \
    Item place = Item(above, true);                                                                                    \
    if (isLeft) {                                                                                                      \
        if (place == Item(self->head->left, true))                                                                     \
            return InsertResult<Item>(insertNode(self, node, above, value), true);                                     \
        else                                                                                                           \
            _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(&place);                                                                                     \
    }                                                                                                                  \
    if (comesBefore(keyOf(place.node->value), keyOf(value)))                                                              \
        return InsertResult<Item>(insertNode(self, node, above, value), true);                                         \
    return InsertResult<Item>(place, false);                                                                           \
}

extern "C" void TextFileIndex_copyPair(void *self, const IndexPair *other) throw();
static inline void copyValue(IndexNode *node, const IndexPair &value) { TextFileIndex_copyPair(&node->value, &value); }
/* matching device: copied as two words without a second test of the address. */
struct WordPair { s32 words[2]; };
#ifndef VERSION_SCPS_15096
static inline void copyValue(WidthNode *node, const LetterWidth &value)
{
    *(WordPair *)&node->value = *(const WordPair *)&value;
}
#endif

/* A new node with a copy of the value. The first parameter only gives the type. */
template <class Node, class Value>
static inline Node *newNode(Node *, const Value &value)
{
    Node *node = (Node *)malloc_alloc_allocate(sizeof(Node));
    void *place = &node->value;
    if (place)
        copyValue(node, value);
    return node;
}

/* Links a new node below another one. The compiler put the making of the node in line for the left side only. */
#define INSERT_NODE(Item, Node, makeNode)                                                                              \
{                                                                                                                      \
    Node *node;                                                                                                        \
    if (above == self->head || side != 0 || comesBefore(keyOf(value), keyOf(above->value))) {                             \
        node = newNode((Node *)0, value);                                                                              \
        above->left = node;                                                                                            \
        if (above == self->head) {                                                                                     \
            self->head->parent = node;                                                                                 \
            self->head->right = node;                                                                                  \
        } else if (above == self->head->left) {                                                                        \
            self->head->left = node;                                                                                   \
        }                                                                                                              \
    } else {                                                                                                           \
        node = makeNode(self, value);                                                                                  \
        above->right = node;                                                                                           \
        if (above == self->head->right)                                                                                \
            self->head->right = node;                                                                                  \
    }                                                                                                                  \
    node->parent = above;                                                                                              \
    node->left = 0;                                                                                                    \
    node->right = 0;                                                                                                   \
    tree_rebalance(node, (void *&)self->head->parent);                                                                  \
    ++self->count;                                                                                                     \
    return Item(node, true);                                                                                           \
}

extern "C" {

/* Deletes the parts of a document, each with its commands. */
struct DocumentPart : CommandList {
    ~DocumentPart() throw();
};
DeleteAll CommandList_deleteAll(PlainPlace<TextCommand *> first, PlainPlace<TextCommand *> last, DeleteAll action) throw();
inline DocumentPart::~DocumentPart() throw()
{
    PlainPlace<TextCommand *> begin = { first }, end = { last };
    CommandList_deleteAll(begin, end, DeleteAll());
    if (limit - first != 0)
        free(first);
}
static inline void deletePart(DocumentPart *part) { delete part; }
DeleteAll DocumentParts_deleteAll(Place<CommandList *> first, Place<CommandList *> last, DeleteAll action)
{
    for (; first != last; ++first)
        deletePart((DocumentPart *)*first);
    return action;
}

void TintList_insert(Tints *self, Place<TextTint *> place, TextTint *const &value)
INSERT_ITEM(TextTint *)

void LettersList_insert(LettersList *self, Place<u16 *> place, u16 *const &value)
INSERT_ITEM(u16 *)

void CommandList_insert(CommandList *self, Place<TextCommand *> place, TextCommand *const &value)
INSERT_ITEM(TextCommand *)

#ifndef VERSION_SCPS_15096
WidthPlace LetterWidths_lowerBound(LetterWidths *self, const u16 &letter) throw()
{
    return lowerBound<WidthPlace>(self, self->head, letter);
}

WidthPlace LetterWidths_insertNode(LetterWidths *self, WidthNode *side, WidthNode *above, const LetterWidth &value);
InsertResult<WidthPlace> LetterWidths_insert(LetterWidths *self, const LetterWidth &value);

WidthPlace LetterWidths_insertNear(LetterWidths *self, WidthPlace place, const LetterWidth &value) throw()
INSERT_NEAR(WidthPlace, WidthNode, LetterWidths_insertNode, LetterWidths_insert)

WidthPlace LetterWidths_find(LetterWidths *self, const u16 &letter)
FIND_KEY(WidthPlace, WidthNode, letter)
#endif

/* HandleList_insert: std::vector::_M_insert_aux for handles. They are a class for the library: it copies them one by one. */
struct HandleItem { s32 handle; };
struct HandleItems { HandleItem *first, *last, *limit; };
Place<HandleItem> copyNew(Place<HandleItem> first, Place<HandleItem> last, Place<HandleItem> out, OutOfLine) throw()
    asm("HandleList_copyNew");
void insertHandle(HandleItems *self, Place<HandleItem> place, const HandleItem &value) asm("HandleList_insert");

static inline void copyItem(HandleItem *place, const HandleItem &value) { new ((void *)place) HandleItem(value); }
static inline HandleItem *copyItemsBackward(HandleItem *first, HandleItem *last, HandleItem *end)
{
    for (s32 count = last - first; count > 0; --count)
        *--end = *--last;
    return end;
}
static inline Place<HandleItem> copyBackward(Place<HandleItem> first, Place<HandleItem> last, Place<HandleItem> end)
{
    return Place<HandleItem>(copyItemsBackward(first.base(), last.base(), end.base()));
}
static inline void destroyItem(HandleItem *item) { item->~HandleItem(); }
static inline __attribute__((always_inline)) void destroyEach(Place<HandleItem> &first, HandleItem *last)
{
    if (first.base() != last) {
        /* matching device: copies of both ends in registers of their own. */
        register HandleItem *item asm("t6") = first.base();
        register HandleItem *end asm("t5") = last;
        register HandleItem *next asm("t7");
        asm("" : "+r"(item), "+r"(end) : "r"(last));
        for (;;) {
            next = item + 1;
            asm("" : "+r"(next) : "r"(item));
            if (next == end)
                break;
            item = next;
        }
        asm("" : "=m"(first) : "m"(*next));
        const_cast<HandleItem *&>(first.base()) = next;
    }
}

void insertHandle(HandleItems *self, Place<HandleItem> place, const HandleItem &value)
{
    if (self->last != self->limit) {
        copyItem(self->last, *(self->last - 1));
        ++self->last;
        HandleItem copy = value;
        copyBackward(place, Place<HandleItem>(self->last - 2), Place<HandleItem>(self->last - 1));
        *place.base() = copy;
    } else {
        const u32 oldSize = u32(self->last - self->first);
        const u32 size = oldSize != 0 ? 2 * oldSize : 1;
        Place<HandleItem> first(Memory::items<HandleItem>(size));
        Place<HandleItem> last(first);
        last = copyNew(Place<HandleItem>(self->first), place, first, OutOfLine());
        copyItem(last.base(), value);
        ++last;
        HandleItem *newLast = copyNew(place, Place<HandleItem>(self->last), last, OutOfLine()).base();
        asm("" : "+r"(newLast), "+m"(self->first));
        Place<HandleItem> old(self->first);
        /* matching device: the last handle is read after the place has been stored. */
        asm("" : "+m"(self->last) : "m"(old));
        register HandleItem *oldLast asm("t7") = self->last;
        destroyEach(old, oldLast);
        Memory::release(self->first, self->limit - self->first);
        self->first = first.base();
        self->last = newLast;
        self->limit = first.base() + size;
    }
}

IndexPlace TextFileIndex_lowerBound(TextFileIndex *self, const IndexKey &key) throw()
{
    return lowerBound<IndexPlace>(self, self->head, key);
}

IndexPlace TextFileIndex_insertNode(TextFileIndex *self, IndexNode *side, IndexNode *above, const IndexPair &value);
InsertResult<IndexPlace> TextFileIndex_insert(TextFileIndex *self, const IndexPair &value);

IndexPlace TextFileIndex_insertNear(TextFileIndex *self, IndexPlace place, const IndexPair &value) throw()
INSERT_NEAR(IndexPlace, IndexNode, TextFileIndex_insertNode, TextFileIndex_insert)

IndexPlace findInIndex(TextFileIndex *self, const IndexKey &key) asm("TextFileIndex_find");
IndexPlace findInIndex(TextFileIndex *self, const IndexKey &key)
FIND_KEY(IndexPlace, IndexNode, key)

#ifndef VERSION_SCPS_15096
WidthNode *LetterWidths_createNode(LetterWidths *self, const LetterWidth &value);
WidthPlace LetterWidths_insertNode(LetterWidths *self, WidthNode *side, WidthNode *above, const LetterWidth &value)
INSERT_NODE(WidthPlace, WidthNode, LetterWidths_createNode)

InsertResult<WidthPlace> LetterWidths_insert(LetterWidths *self, const LetterWidth &value)
INSERT_VALUE(WidthPlace, WidthNode, LetterWidths_insertNode)
#endif

/* Copies handles into new memory. */
struct OneHandle { s32 handle; };
static inline void copyHandle(OneHandle *place, const OneHandle &value) { new ((void *)place) OneHandle(value); }
OneHandle *HandleList_copyNew(Place<OneHandle> first, Place<OneHandle> last, OneHandle *out, OutOfLine)
{
    OneHandle *place = out;
    for (; first != last; ++first, ++place)
        copyHandle(&*place, *first);
    return place;
}

IndexNode *TextFileIndex_createNode(TextFileIndex *self, const IndexPair &value);
IndexPlace TextFileIndex_insertNode(TextFileIndex *self, IndexNode *side, IndexNode *above, const IndexPair &value)
INSERT_NODE(IndexPlace, IndexNode, TextFileIndex_createNode)

InsertResult<IndexPlace> TextFileIndex_insert(TextFileIndex *self, const IndexPair &value)
INSERT_VALUE(IndexPlace, IndexNode, TextFileIndex_insertNode)

/* Two virtual functions of a task that do nothing: most tasks of this file have them. */
void CTask_onAdded(TextTask *self)
{
}

void CTask_onKill(TextTask *self)
{
}

TextStyle *TextStyle_assign(TextStyle *self, const TextStyle *other)
{
    self->color = other->color;
    self->savedColor = other->savedColor;
    self->colorChanged = other->colorChanged;
    self->x = other->x;
    self->y = other->y;
    self->width = other->width;
    self->height = other->height;
    self->spacing = other->spacing;
    self->leading = other->leading;
    self->sizeX = other->sizeX;
    self->sizeY = other->sizeY;
    self->dx = other->dx;
    self->dy = other->dy;
    self->unknown_34 = other->unknown_34;
    self->blinks = other->blinks;
    self->unknown_3A = other->unknown_3A;
    self->scaleX = other->scaleX;
    self->scaleY = other->scaleY;
    self->readingY = other->readingY;
    self->readingSpacing = other->readingSpacing;
    self->offsetX = other->offsetX;
    self->offsetY = other->offsetY;
    self->source = other->source;
    self->file = other->file;
    self->name = other->name;
    self->motion = other->motion;
    self->centred = other->centred;
    self->rate = other->rate;
    self->nextPagePlace = other->nextPagePlace;
    self->nextPageX = other->nextPageX;
    self->nextPageY = other->nextPageY;
    self->readingScale = other->readingScale;
    self->fadeStart = other->fadeStart;
    self->fadeStep = other->fadeStep;
    self->readingX = other->readingX;
#ifndef VERSION_SCPS_15096
    self->gap = other->gap;
#endif
    return self;
}

void DocumentParts_construct(DocumentParts *self, const void *allocator)
{
    self->first = 0;
    self->last = 0;
    self->limit = 0;
}

void DocumentParts_free(DocumentParts *self)
{
    CommandList **first = self->first;
    if (self->limit - first != 0)
        free(first);
}

/* --- Letters and labels: larger functions that the compiler placed here ---------------------------------------------------- */

extern s8 D_0072D3B8, D_0072D3B0;                               /* have the two constants below been made? */
extern __attribute__((weak)) TextVector D_00772020, D_00772010; /* 256 and 1/256, four times */

static inline s32 lowWord(Words v)
{
    s32 x;
    /* matching device: select the low word of a packed integer. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline Words upperPair(Words v) { return (Words)__builtin_mips5900_pcpyud((Doublewords)v, (Doublewords)(s128)0); }
static inline Words wordsOf(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: the high pair is packed first. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

#ifndef VERSION_SCPS_15096
/* Sets the color of a letter: its own color times the tint. The opacity is multiplied by the alpha of the tint and by the
 * fading of the letter. */
void CSpr_updateColor(CSpr *self, s32 opacity)
{
    if (!D_0072D3B8) {
        /* matching device: keep the letter in its register up to here. */
        asm("" : : "r"(self) : "memory");
        D_0072D3B8 = 1;
        D_00772020 = (TextVector)wordsOf(256.0f, 256.0f, 256.0f, 256.0f);
    }
    if (!D_0072D3B0) {
        /* matching device: volatile, so that the flag is stored in front of the constant. */
        *(volatile s8 *)&D_0072D3B0 = 1;
        D_00772010 = (TextVector)wordsOf(0.00390625f, 0.00390625f, 0.00390625f, 0.00390625f);
    }
    Words xy, zw;
    s32 red = self->style.red;
    /* matching device: pack the three integer channels. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(self->style.green), "r"(red));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0), "r"(self->style.blue));
    TextVector packed = (TextVector)__builtin_mips5900_ppacw(zw, xy);
    TextVector color = __builtin_mips5900_vitof0(15, packed, color);
    TextVector scale = __builtin_mips5900_vmul(15, *(TextVector *)&self->tint, D_00772020, *(TextVector *)&self->tint);
    Words factor = (Words)__builtin_mips5900_vftoi0(15, scale, scale);
    color = __builtin_mips5900_vmul(15, color, scale, color);
    color = __builtin_mips5900_vmul(15, color, D_00772010, color);
    Words out = (Words)__builtin_mips5900_vftoi0(15, color, color);
    s32 alpha = lowWord(__builtin_mips5900_prot3w(upperPair(factor)));
    self->alpha = ((opacity * alpha >> 8) * self->fade) >> 8;
    self->style.color = gs_packRgbaq(lowWord(out), lowWord(__builtin_mips5900_prot3w(out)), lowWord(upperPair(out)),
                                      self->alpha, (s32)self->style.q);
    self->shown = 1;
}
#endif

struct LayoutManager {};
struct MarkMotion { u8 unused[8]; f32 length; };
struct NextPageMark {
    MarkMotion *motion;
    s32 count, index;
    void *data;
    s32 unknown_10, unknown_14, unknown_18;
};

extern LayoutManager *boss_cutinLoader;
s32 LayoutFinder_find(LayoutManager *, const char *file, const char *folder, const char *name); /* finds a picture with motions */
void Layout_setFile(NextPageMark *, s32 picture);
void Layout_createSprites(NextPageMark *, s32);
void Layout_setPriority(NextPageMark *, s32);
void Layout_setBrightness(NextPageMark *, f32);
void Layout_setTextureMode(NextPageMark *, s32);
void Layout_setFlags(NextPageMark *, s32);
void Layout_setPlaceFrame(NextPageMark *, f32 time);
void Layout_setTextureFrame(NextPageMark *, f32 time);
void Layout_setScaleFrame(NextPageMark *, f32 time, f32, f32);
void Layout_setOpacityFrame(NextPageMark *, f32 time);
void Layout_setOffset(NextPageMark *, f32 x, f32 y);               /* its place */

static inline LayoutManager *layoutManager()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutManager;
    return boss_cutinLoader;
}

/* Makes the mark for the next page. "box" is the place and the size of the last letter. */
void TextPanel_makeNextPageMark(TextPanel *self, s128 box)
{
    if (self->showsNextPage && LayoutFinder_find(layoutManager(), "ui_nextpage", "/static", "ui_static")) {
        NextPageMark *mark = new NextPageMark;
        mark->motion = 0;
        mark->index = 0;
        mark->count = 0;
        mark->data = 0;
        mark->unknown_10 = 0;
        mark->unknown_14 = 0;
        self->nextPage = mark;
        Layout_setFile(mark, LayoutFinder_find(layoutManager(), "ui_nextpage", "/static", "ui_static"));
        Layout_createSprites(mark, 12);
        Layout_setPriority(self->nextPage, 2);
        Layout_setBrightness(self->nextPage, 0.0f);
        Layout_setTextureMode(self->nextPage, 5);
        self->nextPageTime = 0;
        f32 width = 512.0f;
        Words cursor = wordsOf(getX(box) / width, getY(box) / pictureHeight, 1.0f, 1.0f);
        *(Words *)&self->cursorOffset = wordsOf(-0.85f, -0.8f, 0.0f, 0.0f);
        *(Words *)&self->cursor = cursor;
    }
}

static inline bool isNextPagePlace(const TextPanel *self, const TextName &name)
{
    return sameName(self->style.nextPagePlace.lo, name.lo) && sameName(self->style.nextPagePlace.hi, name.hi);
}

/* Advances the mark for the next page by one frame and puts it at its place. */
void TextPanel_updateNextPageMark(TextPanel *self)
{
    TextName resource, specified, cursor;
    if (!self->nextPage || self->frame == self->nextPageFrame)
        return;
    self->nextPageFrame = self->frame;
    f32 step = 1.0f;
    self->nextPageTime += step;
    if (self->nextPageTime >= self->nextPage->motion->length)
        self->nextPageTime -= self->nextPage->motion->length;
    Layout_setFlags(self->nextPage, 4);
    Layout_setBrightness(self->nextPage, step);
    Layout_setPlaceFrame(self->nextPage, self->nextPageTime);
    Layout_setTextureFrame(self->nextPage, self->nextPageTime);
    Layout_setScaleFrame(self->nextPage, self->nextPageTime, step, step);
    Layout_setOpacityFrame(self->nextPage, self->nextPageTime);
    static const NameText asResource = {"AS_RESOURCE"}, asSpecified = {"AS_SPECIFIED"}, atCursor = {"CURSOR"};
    if (isNextPagePlace(self, resource = nameOf(asResource)))
        return;
    if (isNextPagePlace(self, specified = nameOf(asSpecified))) {
        Layout_setOffset(self->nextPage, self->style.nextPageX, self->style.nextPageY);
    } else if (isNextPagePlace(self, cursor = nameOf(atCursor))) {
        TextVector offset = (TextVector)self->cursorOffset;
        s128 place = (s128)__builtin_mips5900_vadd(15, offset, (TextVector)self->cursor, offset);
        Layout_setOffset(self->nextPage, getX(place), getY(place));
    }
}

/* An empty string of the C++ library: the one that all share. */
struct PanelAllocator { PanelAllocator() throw() {} ~PanelAllocator() throw(); } __attribute__((aligned(16)));
inline PanelAllocator::~PanelAllocator() throw() { allocator_destruct_Char(this); }
struct TextHolder {
    char *letters;

    TextHolder(char *letters, const PanelAllocator &) : letters(letters) {}
};
struct EmptyText {
    TextHolder holder;

    EmptyText(const PanelAllocator &a) : holder(D_00772900.share(), a) {}
    static void *operator new(u32, void *place) { return place; }
    EmptyText() : holder(D_00772900.share(), PanelAllocator()) {}
};
struct UnusedAllocator { u8 unused[16]; } __attribute__((aligned(16)));

void HandleList_construct(HandleList *self, const void *allocator);
void allocator_destruct_Handle(void *);                                     /* empty */
void LetterWidths_construct(void *self, const void *allocator);
void LetterWidths_makeEmpty(void *self);

/* Constructor: no letters yet, all lists empty, and a copy of the style. */
void TextPanel_construct(TextPanel *self, TextLabel *label, const TextStyle *style)
{
    /* matching device: store the label as a number. With the store of a pointer the compiler takes other registers. */
    *(s32 *)&self->label = (s32)label;
    TextStyle *own = &self->style;
    new (&self->fileName) EmptyText;
#ifdef VERSION_SCPS_15096
    new (&self->key) EmptyText;
#else
    void **widths;
    {
        PanelAllocator allocator;
        new (&self->key) EmptyText(allocator);
        /* matching device: finish the string before the address of the widths is taken. */
        asm("" : "+r"(self) : "m"(self->key));
        widths = &self->widths;
    }
#endif
    self->document = SHandle_none();
    self->part = 0;
    self->state = TEXT_BEGINS_PART;
    self->letter = 0;
    self->stays = 0;
    self->instant = 0;
    self->quiet = 0;
    self->fadesIn = 1;
    self->yellow = 0;
    self->colored = 1;
    self->readingCount = 0;
    self->readingLetter = 0;
    *(TextVector *)&self->wordStart = zeroVector;
    *(TextVector *)&self->wordEnd = zeroVector;
    self->wordMiddle = 0;
    UnusedAllocator allocator[4];
    HandleList_construct(&self->reading, allocator);
    allocator_destruct_Handle(allocator);
    self->command = 0;
    self->commands.first = 0;
    self->commands.last = 0;
    self->commands.limit = 0;
    self->texts.first = 0;
    self->texts.last = 0;
    self->texts.limit = 0;
    self->text = 0;
    self->readings.first = 0;
    self->readings.last = 0;
    self->readings.limit = 0;
    self->nextReading = 0;
#ifndef VERSION_SCPS_15096
    self->letters.first = 0;
    self->letters.last = 0;
    self->letters.limit = 0;
#endif
    self->line.first = 0;
    self->line.last = 0;
    self->line.limit = 0;
    self->given = 0;
    self->plain = 0;
    self->entrance = ENTRANCE_NONE;
    self->entry = 0;
    self->entryCommands = 0;
    self->partCount = 0;
    self->ownCommands.first = 0;
    self->ownCommands.last = 0;
    self->ownCommands.limit = 0;
    self->opacity = 1.0f;
    self->ended = 0;
    self->drawMode = TEXT_DRAW_NORMAL;
    self->style.file = 0;
    TextStyle_assign(own, style);
    TextStyle_resetColor(own);
    TextStyle_onChanged(own);
    self->tints.first = 0;
    self->tints.last = 0;
    self->tints.limit = 0;
    self->shades.first = 0;
    self->shades.last = 0;
    self->shades.limit = 0;
    self->nextPage = 0;
    self->nextPageTime = 0;
    *(TextVector *)&self->box = zeroVector;
    Octaword_fromText(&self->listener, "a_demo");
    self->showsNextPage = 1;
    self->canHurry = 0;
    self->hurries = 0;
    self->unknown_234 = 0;
    self->canSkip = 0;
    self->followsVoice = 0;
    self->effect = 2;
    self->nextPageFrame = -1;
    self->frame = 0;
    self->column = 0;
    self->goesOn = 0;
    self->ignoresButtons = 0;
    self->page.first = 0;
    self->page.last = 0;
    self->page.limit = 0;
    self->moved = 0;
    self->lastLetter = 0;
    self->placeSumX = 0;
    self->placeSumY = 0;
    self->canMove = 0;
    self->settleFrame = 20;
    self->letterDelay = 0;
    self->stepsPerFrame = 255;
#ifndef VERSION_SCPS_15096
    UnusedAllocator last;
    LetterWidths_construct(widths, &last);
    self->widthCount = 0;
    LetterWidths_makeEmpty(widths);
    self->placeFrame = 0;
    self->resetsColor = 0;
    self->tintFrame = 0;
#endif
    self->look = TEXT_LOOK_NONE;
    /* matching device: store the vector after the other members. */
    asm("" : : "m"(self->look));
    *(TextVector *)&self->place = zeroVector;
}

/* Deletes all that the panel owns: the mark for the next page, the tints, the letters, the commands and the texts. */
void TextPanel_destruct(TextPanel *self)
{
    NoAllocator allocator;
    if (self->nextPage) {
        Layout_clear(self->nextPage);
        NextPageMark *mark = self->nextPage;
        if (mark) {
            Layout_clear(mark);
            _ZdlPv(mark);
        }
        self->nextPage = 0;
    }
    PlainPlace<TextTint *> first = { self->tints.first }, last = { self->tints.last };
    TintList_deleteAll(first, last, DeleteAll());
    PlainPlace<TextTint *> first2 = { self->shades.first }, last2 = { self->shades.last };
    TintList_deleteAll(first2, last2, DeleteAll());
    TextPanel_clearPart(self);
    TextPanel_dismissLetters(self);
    if (self->given) {
        textMemory_free(self->given, "no-specified");
        self->given = 0;
    }
    if (self->plain) {
        textMemory_free(self->plain, "no-specified");
        self->plain = 0;
    }
    PlainPlace<TextCommand *> firstOwn = { self->ownCommands.first }, lastOwn = { self->ownCommands.last };
#ifndef VERSION_SCPS_15096
    register LetterWidths *widths asm("s2") = (LetterWidths *)&self->widths;
#endif
    /* matching device: take the addresses here, long before they are used. */
    HandleList *reading = &self->reading;
    char **keyText = &self->key;
#ifdef VERSION_SCPS_15096
    asm("" : "+r"(reading), "+r"(keyText));
#else
    asm("" : "+r"(widths), "+r"(reading), "+r"(keyText), "+m"(self->ownCommands.first));
#endif
    CommandList_deleteAll(firstOwn, lastOwn, DeleteAll());
    CLEAR(self->ownCommands);
    self->moved = 0;
    *(TextVector *)&self->place = zeroVector;
#ifndef VERSION_SCPS_15096
    LetterWidths_clear(widths);
    LetterWidths_freeHeader(widths);
#endif
    HandleList_destroyAll(self->page.first, self->page.last, 0);
    HandleList_free(self->page.first, self->page.limit - self->page.first);
    TintList_free(self->shades.first, self->shades.limit - self->shades.first);
    TintList_free(self->tints.first, self->tints.limit - self->tints.first);
    CommandList_free(self->ownCommands.first, self->ownCommands.limit - self->ownCommands.first);
    HandleList_destroyAll(self->line.first, self->line.last, 0);
    HandleList_free(self->line.first, self->line.limit - self->line.first);
#ifndef VERSION_SCPS_15096
    HandleList_destroyAll(self->letters.first, self->letters.last, 0);
    HandleList_free(self->letters.first, self->letters.limit - self->letters.first);
#endif
    LettersList_free(self->readings.first, self->readings.limit - self->readings.first);
    LettersList_free(self->texts.first, self->texts.limit - self->texts.first);
    CommandList_free(self->commands.first, self->commands.limit - self->commands.first);
    s32 *firstLetter = self->reading.first;
    HandleList_destroyAll(firstLetter, self->reading.last, 0);
    HandleList_destruct(reading);
    StringMemory *key = (StringMemory *)self->key - 1;
    if (exchangeAndAdd(&key->otherUsers, -1) <= 0)
        string_Rep_M_destroy(key, &allocator);
    allocator_destruct_Char(&allocator);
    char **fileText = &self->fileName;
    asm("" : "+r"(fileText));
    string_Alloc_hider_destruct(keyText);
    StringMemory *fileName = (StringMemory *)self->fileName - 1;
    if (exchangeAndAdd(&fileName->otherUsers, -1) <= 0)
        string_Rep_M_destroy(fileName, &allocator);
    allocator_destruct_Char(&allocator);
    string_Alloc_hider_destruct(fileText);
}

/* The tasks below a label: its letters. */
struct LetterPlace {
    /* matching device: each iterator takes 16 bytes on the stack. */
    ListLink *node __attribute__((aligned(16)));

    LetterPlace(ListLink *node) : node(node) {}
    s32 &operator*() const { return ((ListNode<s32> *)node)->value; }
    LetterPlace &operator++() { node = node->next; return *this; }
    bool operator!=(const LetterPlace &other) const { return node != other.node; }
};
struct LetterTasks {
    ListNode<s32> *head;

    LetterPlace begin() { return LetterPlace(head->next); }
    LetterPlace end() { return LetterPlace(head); }
};
struct LabelInfo { LetterTasks *tasks; };
static inline LabelInfo *infoOf(TextPanel *panel) { return (LabelInfo *)panel->label->info; }

/* Lets all letters of a text fade out. */
void TextPanel_dismissLetters(TextPanel *self)
{
    if (!self->label || !infoOf(self)->tasks)
        return;
    for (LetterPlace i = infoOf(self)->tasks->begin(); i != infoOf(self)->tasks->end(); ++i) {
        s32 letter = *i;
        if ((u8)SHandle_isAlive(letter))
            CSpr_leave(letterOf(letter));
    }
}

/* Puts the letters of a reading side by side above the middle of their word. */
void TextPanel_placeReading(TextPanel *self)
{
    u32 i = 0;
    f32 spacing = self->style.readingSpacing * 12.0f;
    s32 count = self->reading.last - self->reading.first;
    f32 left = self->wordMiddle - spacing * (f32)count * 0.5f + self->style.readingX;
    s32 *first;
    /* matching device: a loop with jumps, which loads the first letter anew for each test. */
    goto test;
visit:
    {
        u32 offset = i * sizeof(*first);
        s32 letter = *(s32 *)((u8 *)first + offset);
        if ((u8)SHandle_isAlive(letter)) {
            CSpr_setPlace(letterOf(letter), left + ((f32)i * spacing), SAME_PLACE);
            CSpr_setVisible(letterOf(letter), 1);
        }
        i += 1;
    }
test:
    first = self->reading.first;
    if (i < (u32)(self->reading.last - first))
        goto visit;
}

u128 simd_Vector_with(u128 vector, s32 index, f32 value);          /* a vector with one other number */

/* A vector whose numbers are read and written by their index. */
struct IndexedVector;
struct VectorNumber {
    IndexedVector *const vector;
    const s32 index;

    VectorNumber(IndexedVector *vector, s32 index) : vector(vector), index(index) {}
    void operator=(f32 value) const;
    operator f32() const;
};
struct IndexedVector {
    u128 all;
    VectorNumber operator[](s32 index) { return VectorNumber(this, index); }
};
inline VectorNumber::operator f32() const
{
    u128 shifted;
    /* matching device: move the number to the low word with the shift register of the processor. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->all));
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}
inline void VectorNumber::operator=(f32 value) const { vector->all = simd_Vector_with(vector->all, index, value); }

static inline u128 withY(u128 v, f32 y)
{
    Words pair;
    /* matching device: put the new y beside x, then rotate both into place. */
    asm("pextlw %0,%1,%2" : "=r"(pair) : "r"(y), "r"(v));
    Words low = __builtin_mips5900_prot3w(pair);
    Doublewords high = __builtin_mips5900_pcpyud((Doublewords)v, (Doublewords)v);
    return (u128)__builtin_mips5900_pcpyld(high, (Doublewords)low);
}

/* The place and the size of the next letter of a reading. TextPanel_placeReading gives it its final x later. */
u128 TextPanel_getReadingBox(TextPanel *self)
{
    IndexedVector box = *(IndexedVector *)&self->wordStart;
    f32 scale = self->style.readingScale;
    f32 rest = box[2] * (1.0f - scale) * 0.66f;
    box[2] = box[2] * scale * 0.66f;
    box[3] = box[3] * scale * 0.66f;
    box[1] = box[1] - 15.0f;
    box[1] = box[1] + self->style.readingY;
    box[0] = self->wordMiddle - self->readingLetter * 18.0f * 0.5f + (u32)self->letter * 18.0f + rest * 0.5f;
    return withY(box.all, 100.0f);
}

/* Moves all letters of a text and gives them another offset. */
void TextPanel_moveLetters(TextPanel *self, f32 x, f32 y, f32 offsetX, f32 offsetY)
{
    if (!self->label || !infoOf(self)->tasks)
        return;
    for (LetterPlace i = infoOf(self)->tasks->begin(); i != infoOf(self)->tasks->end(); ++i) {
        s32 letter = *i;
        if ((u8)SHandle_isAlive(letter)) {
            CSpr_move(letterOf(letter), x, y);
            CSpr_setOffset(letterOf(letter), offsetX, offsetY);
        }
    }
}

/* An iterator of the list of tints that is compared by value. */
struct TintStep {
    TextTint **item;

    TintStep(TextTint **item) : item(item) {}
    TextTint *&operator*() const { return *item; }
    TintStep &operator++() { ++item; return *this; }
};
static inline bool isSame(const TintStep &a, const TintStep &b) { return a.item == b.item; }
static inline bool isOtherStep(const TintStep &a, const TintStep &b) { return !isSame(a, b); }
static inline bool isEmpty(TextTint **first, TextTint **last) { return isSame(TintStep(first), TintStep(last)); }
static inline s128 multiplyColors(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vmul(15, (TextVector)a, (TextVector)b, (TextVector)b);
}

/* Multiplies the tints and the shades of a text and gives both products and the opacity to all of its letters. */
void TextPanel_tintLetters(TextPanel *self)
{
    if (!self->label || !infoOf(self)->tasks)
        return;
    s128 shade = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);
    s128 tint = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);
    if (!isEmpty(self->tints.first, self->tints.last))
        for (TintStep i = TintStep(self->tints.first); isOtherStep(i, TintStep(self->tints.last)); ++i)
            tint = multiplyColors(tint, TextTint_getColor(*i));
    if (!isEmpty(self->shades.first, self->shades.last))
        for (TintStep i = TintStep(self->shades.first); isOtherStep(i, TintStep(self->shades.last)); ++i)
            shade = multiplyColors(shade, TextTint_getColor(*i));
    for (LetterPlace i = infoOf(self)->tasks->begin(); i != infoOf(self)->tasks->end(); ++i) {
        s32 letter = *i;
        if ((u8)SHandle_isAlive(letter)) {
            letterOf(letter)->opacity = self->opacity;
            letterOf(letter)->tint = tint;
            letterOf(letter)->shade = shade;
        }
    }
}

/* Frees the letters and the readings of a text, deletes the commands that were made for it, and empties all four lists. */
void TextPanel_clearPart(TextPanel *self)
{
    Place<u16 *> i;
    for (i = Place<u16 *>(self->texts.first); i != Place<u16 *>(self->texts.last); ++i)
        textMemory_free(*i, "no-specified");
    for (i = Place<u16 *>(self->readings.first); i != Place<u16 *>(self->readings.last); ++i)
        textMemory_free(*i, "no-specified");
    CLEAR(self->texts);
    CLEAR(self->commands);
    CLEAR(self->readings);
    PlainPlace<TextCommand *> last = { self->ownCommands.last }, first = { self->ownCommands.first };
    CommandList_deleteAll(first, last, DeleteAll());
    CLEAR(self->ownCommands);
}

/* --- More code of the C++ library ------------------------------------------------------------------------------------------ */

typedef TextTint *TintPointer;
typedef u16 *LettersPointer;
typedef TextCommand *CommandPointer;

void TintList_push(TintList *self, TextTint *const &tint)
{
    if (self->last != self->limit) {
        new (self->last) TintPointer(tint);
        ++self->last;
    } else {
        TintList_insert((Tints *)self, Place<TextTint *>(self->last), tint);
    }
}

void LettersList_push(LettersList *self, u16 *const &text)
{
    if (self->last != self->limit) {
        new (self->last) LettersPointer(text);
        ++self->last;
    } else {
        LettersList_insert(self, Place<u16 *>(self->last), text);
    }
}

void CommandList_push(CommandList *self, TextCommand *const &command)
{
    if (self->last != self->limit) {
        new (self->last) CommandPointer(command);
        ++self->last;
    } else {
        CommandList_insert(self, Place<TextCommand *>(self->last), command);
    }
}

/* The memory of a vector: freed unless it has none. */
void LetterBuffer_free(u16 *first, u32 count)
{
    if (count != 0)
        free(first);
}

#ifndef VERSION_SCPS_15096
/* std::map::operator[]. TextLabel_setLetterWidth has the same in line. */
f32 &LetterWidths_get(LetterWidths *self, const u16 &letter)
{
    WidthPlace i = self->lowerBound(letter);
    if (i == self->end() || self->comparison()(letter, (*i).letter))
        i = self->insertHere(i, LetterWidth(letter, f32()));
    return (*i).width;
}

void LetterWidths_copyIterator(WidthPlace *self, const WidthPlace *other) throw()
{
    *(s32 *)self = *(const s32 *)other;
}
#endif

/* std::vector::erase for a range. */
Place<s32> HandleList_erase(HandleList *self, Place<s32> first, Place<s32> last)
{
    s32 *tail = HandleList_copy(last.base(), self->last, first.base(), 0);
    Place<s32> end(self->last);
    for (Place<s32> i(tail); i != end; ++i)
        ;
    self->last -= last - first;
    return first;
}

s32 *HandleList_copy(s32 *first, s32 *last, s32 *out, s32 category)
{
    s32 count;
    for (count = last - first; count > 0; count--) {
        *out = *first;
        first++;
        out++;
    }
    return out;
}

/* The destructors of numbers, which do nothing. */
void HandleList_destroy(Place<s32> first, Place<s32> last, s32 category)
{
    for (; first != last; ++first)
        ;
}

void HandleList_push(HandleList *self, const s32 &handle)
{
    if (self->last != self->limit) {
        new (self->last) s32(handle);
        ++self->last;
    } else {
        HandleList_insert(self, Place<s32>(self->last), handle);
    }
}

void TextFileIndex_clear(void *self);
void TextFileIndex_freeNode(void *node, s32 count);
void TextFileIndex_destruct(void *self)
{
    TextFileIndex_clear(self);
    TextFileIndex_freeNode(*(void **)self, 1);
    /* matching device: keep the last call from becoming a jump. */
    asm volatile("");
}

void TextFileIndex_copyPair(void *self, const IndexPair *other) throw()
{
    string_constructCopy((String *)self, *(const String *)other);
    ((IndexPair *)self)->entry = other->entry;
}

void TextFileIndex_destroyPair(IndexPair *self) throw()
{
    StringMemory *memory = (StringMemory *)self->key.letters - 1;
    NoAllocator a;
    if (exchangeAndAdd(&memory->otherUsers, -1) <= 0)
        string_Rep_M_destroy(memory, &a);
    allocator_destruct_Char(&a);
    string_Alloc_hider_destruct(self);
}

void TextFileIndex_makeIterator(IndexPlace *self, IndexNode *node) throw()
{
    self->node = node;
}

/* std::map::operator[]. TextFile_buildIndex has the same in line. */
TextFileEntry *&entryInIndex(TextFileIndex *self, const IndexKey &key) asm("TextFileIndex_get");
TextFileEntry *&entryInIndex(TextFileIndex *self, const IndexKey &key)
{
    IndexPlace i = self->lowerBound(key);
    if (i == self->plainEnd() || self->comparison()(key, (*i).key))
        i = self->insertHere(i, IndexPair(key, (TextFileEntry *)0));
    return (*i).entry;
}

void TextFileIndex_copyIterator(IndexPlace *self, const IndexPlace *other) throw()
{
    *(s32 *)self = *(const s32 *)other;
}

void TextFileIndex_makeEmpty(void *self);
void TextFileIndex_construct(void *self) throw()
{
    TextFileIndex *index = (TextFileIndex *)self;
    NoAllocator a;
    index->head = 0;
    index->head = (IndexNode *)malloc_alloc_allocate(sizeof(IndexNode));
    index->count = 0;
    TextFileIndex_makeEmpty(index);
}

void TextFileIndex_freeNode(void *node, s32 count)
{
    if (count != 0)
        free(node);
}

/* The head of an empty map is its own first and last node. */
void TextFileIndex_makeEmpty(void *self)
{
    TextFileIndex *index = (TextFileIndex *)self;
    IndexNode *head = index->head;
    head->color = TREE_RED;
    head->parent = 0;
    index->head->left = index->head;
    index->head->right = index->head;
}

void TextFileIndex_eraseSubtree(TextFileIndex *self, IndexNode *node);
void TextFileIndex_clear(void *self)
{
    TextFileIndex *index = (TextFileIndex *)self;
    if (index->count != 0) {
        TextFileIndex_eraseSubtree(index, index->head->parent);
        index->count = 0;
        index->head->left = index->head;
        index->head->parent = 0;
        index->head->right = index->head;
    }
}

static inline void deleteCommand(TextCommand *command)
{
    if (command) {
        CRichTextElement_destruct(command);
        _ZdlPv(command);
    }
}
DeleteAll CommandList_deleteAll(PlainPlace<TextCommand *> first, PlainPlace<TextCommand *> last, DeleteAll action) throw()
{
    for (; first != last; ++first)
        deleteCommand(*first);
    return action;
}

void CommandList_free(TextCommand **first, s32 count)
{
    if (count != 0)
        free(first);
}

/* Ends the temporary allocator of a list of handles; there is nothing to do. */
void allocator_destruct_Handle(void *)
{
}

void HandleList_construct(HandleList *self, const void *allocator)
{
    self->first = 0;
    self->last = 0;
    self->limit = 0;
}

static inline void deleteTint(TextTint *tint)
{
    if (tint) {
        TextTint_destruct(tint);
        _ZdlPv(tint);
    }
}
DeleteAll TintList_deleteAll(PlainPlace<TextTint *> first, PlainPlace<TextTint *> last, DeleteAll action)
{
    for (; first != last; ++first)
        deleteTint(*first);
    return action;
}

void TintList_free(TextTint **first, s32 count)
{
    if (count != 0)
        free(first);
}

void LettersList_free(u16 **first, s32 count)
{
    if (count != 0)
        free(first);
}

void HandleList_free(s32 *first, s32 count)
{
    if (count != 0)
        free(first);
}

/* Deletes a node and all below it. */
void TextFileIndex_eraseSubtree(TextFileIndex *self, IndexNode *node)
{
    while (node != 0) {
        TextFileIndex_eraseSubtree(self, node->right);
        IndexNode *left = node->left;
        TextFileIndex_destroyPair(&node->value);
        TextFileIndex_freeNode(node, 1);
        node = left;
    }
}

void HandleList_destruct(HandleList *self)
{
    s32 *first = self->first;
    HandleList_free(first, self->limit - first);
}

#ifndef VERSION_SCPS_15096
void LetterWidths_freeHeader(LetterWidths *self)
{
    free(self->head);
}

void LetterWidths_eraseSubtree(LetterWidths *self, WidthNode *node);
void LetterWidths_clear(LetterWidths *self)
{
    if (self->count != 0) {
        LetterWidths_eraseSubtree(self, self->head->parent);
        self->count = 0;
        self->head->left = self->head;
        self->head->parent = 0;
        self->head->right = self->head;
    }
}

WidthNode *LetterWidths_createNode(LetterWidths *self, const LetterWidth &value)
{
    WidthNode *node = (WidthNode *)IndexMemory::allocate(sizeof(WidthNode));
    void *place = &node->value;
    if (place)
        copyValue(node, value);
    return node;
}
#endif

IndexNode *TextFileIndex_createNode(TextFileIndex *self, const IndexPair &value)
{
    IndexNode *node = (IndexNode *)IndexMemory::allocate(sizeof(IndexNode));
    void *place = &node->value;
    if (place)
        copyValue(node, value);
    return node;
}

void HandleList_destroyAll(s32 *first, s32 *last, s32 category)
{
    for (; first != last; ++first) {
    }
}

#ifndef VERSION_SCPS_15096
void LetterWidths_construct(void *self, const void *allocator)
{
    LetterWidths *widths = (LetterWidths *)self;
    widths->head = 0;
    widths->head = (WidthNode *)IndexMemory::allocate(sizeof(WidthNode));
}

void LetterWidths_makeEmpty(void *self)
{
    LetterWidths *widths = (LetterWidths *)self;
    WidthNode *head = widths->head;
    head->color = 0;
    head->parent = 0;
    widths->head->left = widths->head;
    widths->head->right = widths->head;
}

void LetterWidths_freeNode(WidthNode *node, s32 count);
void LetterWidths_eraseSubtree(LetterWidths *self, WidthNode *node)
{
    while (node != 0) {
        LetterWidths_eraseSubtree(self, node->right);
        WidthNode *left = node->left;
        LetterWidths_freeNode(node, 1);
        node = left;
    }
}

void LetterWidths_freeNode(WidthNode *node, s32 count)
{
    if (count != 0)
        free(node);
}
#endif
}
