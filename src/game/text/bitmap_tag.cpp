/*
 * The tag "bitmap", a picture of a button in a text; include/game/text/bitmap_tag.h describes it.
 */

#include "game/text/bitmap_tag.h"

struct ButtonTextures;

extern "C" {
extern const void *BitmapTagHandler_vtable[];
extern ButtonPicture buttonPicture;
extern Button buttonPicture_name;                               /* matching device: buttonPicture.button with its own address */

void TagHandler_destruct_base(TagHandler *) throw();
simd::Octaword Octaword_fromText(const char *) throw();
ButtonTextures *getTexDb();                                /* the textures of the interface */
s32 TexDb_findText(ButtonTextures *, const char *name);          /* one of them */

void _ZSt20__throw_out_of_rangePKc(const char *) throw();
s32 string_compare(const String *, const String *) throw();      /* compare */
void vector_destroyPointers_String(String *first, String *last, s32) throw();   /* ends the strings of a vector */
void StringVector_free(String *first, s32 count) throw();
}

/* The first comparison of BitmapTagHandler_run is expanded in place, the others are calls. */
static inline bool isSameInPlace(const String &a, const String &b) { return a.compare(b) == 0; }
static inline bool isSame(const String &a, const String &b) { return string_compare(&a, &b) == 0; }

/* The parts of a tag. */
struct TagParts {
    String *first, *last, *limit;

    u32 size() const { return last - first; }
    String &at(u32 i)
    {
        if (i >= size())
            _ZSt20__throw_out_of_rangePKc("vector");
        return first[i];
    }
    ~TagParts()
    {
        vector_destroyPointers_String(first, last, 0);
        StringVector_free(first, limit - first);
    }
};

extern "C" {

TagParts text_split(String text, s32 separator) throw();     /* splits a text */

static inline void want(const char *name, s16 letter)
{
    buttonPicture_name.name = Octaword_fromText(name);
    buttonPicture_name.letter = letter;
}

/* A tag without a name, or with another one, gives the triangle. */
s32 BitmapTagHandler_run(BitmapTagHandler *, const char *tag)
{
    String text(tag);
    TagParts parts = text_split(text, '%');
    String name;
    if (parts.size() > 1)
        name = parts.at(1);
    if (isSameInPlace(name, String("triangle")))
        want("triangle", (s16)LETTER_TRIANGLE);
    else if (isSame(name, String("cross")))
        want("cross", (s16)LETTER_CROSS);
    else if (isSame(name, String("circle")))
        want("circle", (s16)LETTER_CIRCLE);
    else if (isSame(name, String("square")))
        want("square", (s16)LETTER_SQUARE);
    else
        want("triangle", (s16)LETTER_TRIANGLE);
    buttonPicture.isWanted = true;
    return 1;
}

static inline void constructHandler(BitmapTagHandler *self)
{
    TagHandler_construct_base(self);
    *(const void ***)self = BitmapTagHandler_vtable;
    self->name = Octaword_fromText("BitmapTagHandler");
    TagHandler_setTag(self, "bitmap");
}

void BitmapTagHandler_construct_base(BitmapTagHandler *self) { constructHandler(self); }
void BitmapTagHandler_construct(BitmapTagHandler *self) { constructHandler(self); }

/* matching device: the reference keeps the compiler from a jump at the end of the destructor. */
static inline void destructBase(BitmapTagHandler *const &self) { TagHandler_destruct_base(self); }

ButtonPicture *buttonPicture_get() { return &buttonPicture; }

s32 ButtonPicture_getTexture(ButtonPicture *, u32 letter)
{
    switch (letter) {
    case LETTER_TRIANGLE:
        return TexDb_findText(getTexDb(), "triangle");
    case LETTER_CROSS:
        return TexDb_findText(getTexDb(), "cross");
    case LETTER_CIRCLE:
        return TexDb_findText(getTexDb(), "circle");
    case LETTER_SQUARE:
        return TexDb_findText(getTexDb(), "square");
    }
    return 0;
}

/* Written by the compiler for the constructor of buttonPicture. */
void buttonPicture_initStatics(s32 isStart, s32 priority)
{
    if (((priority ^ 0xFFFF) | (isStart ^ 1)) == 0) {
        buttonPicture.isWanted = false;
        buttonPicture.button.name = Octaword_fromText("triangle");
        buttonPicture.button.letter = (s16)LETTER_TRIANGLE;
    }
}

void buttonPicture_runInitStatics() { buttonPicture_initStatics(1, 0xFFFF); }

void BitmapTagHandler_destruct(BitmapTagHandler *self)
{
    *(const void ***)self = BitmapTagHandler_vtable;
    destructBase(self);
}

void BitmapTagHandler_delete(BitmapTagHandler *self)
{
    *(const void ***)self = BitmapTagHandler_vtable;
    TagHandler_destruct_base(self);
    _ZdlPv(self);
}

/* What a handler does if its class has no function for it: nothing. */
void TagHandler_onPrepare(TagHandler *, simd::Octaword) {}
void TagHandler_onTextEndDefault(TagHandler *, simd::Octaword) {}
void TagHandler_updateBusy(TagHandler *) {}

void StringVector_free(String *first, s32 count) throw()
{
    if (count != 0)
        free(first);
}

}
