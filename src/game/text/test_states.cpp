/*
 * The current state of a stack of states (include/game/text/stage_text.h) and small tools for strings.
 */

#include "game/text/stage_text.h"
#include "game/text/test_states.h"

/* std::ios_base::Init. */
struct StreamsStart;

extern "C" {
extern StreamsStart textTools_streams;
void std_ios_base_Init_construct(StreamsStart *);                             /* constructor */
void std_ios_base_Init_destruct(StreamsStart *);                             /* destructor */

void _ZSt20__throw_out_of_rangePKc(const char *);
void _ZSt20__throw_length_errorPKc(const char *);
s32 islower(s32 letter);                                  /* islower */
s32 isupper(s32 letter);                                  /* isupper */
s32 tolower(s32 letter);                                  /* tolower */
s32 toupper(s32 letter);                                  /* toupper */
void string_M_leak_hard(String *) throw();                           /* _M_leak_hard: from now on the letters are not shared */
void string_M_leak(const String *);                             /* _M_leak: the same if it was not so before */
void string_M_mutate(String *, u32 place, u32 oldLength, u32 newLength) throw(); /* _M_mutate */
String *string_replaceRepeatedChar(String *, char *first, char *last, u32 count, char letter) throw(); /* replace */
u32 string_findCharsN(const String *, const char *, u32 place, u32 length); /* find */
void vector_pushBack_String(TextParts *, const String &) throw();        /* push_back */
}

/* A place in a vector or in a string. */
struct PartPlace {
    String *place;
    explicit PartPlace(String *const &place) : place(place) {}
};
struct LetterPlace {
    char *place;
    LetterPlace() {}
    explicit LetterPlace(char *const &place) : place(place) {}
    LetterPlace operator+(const u32 &count) const { return LetterPlace(place + count); }
};

extern "C" {
void _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs(TextParts *, PartPlace, const String &) throw(); /* _M_insert_aux: insert when the memory is full */
String &string_M_replace_safe_constCharRange_places(String *, LetterPlace, LetterPlace, const char *, const char *) __asm__("string_M_replace_safe_constCharRange");
String &string_M_replace_constCharRange(String *, LetterPlace, LetterPlace, const char *, const char *, s32); /* the same without a check */

State *StateStack_current(StateStack *self)
{
    StateDeque *states = self->states;
    StatePlace place;
    place.current = states->finish.current;
    place.first = states->finish.first;
    place.last = states->finish.last;
    place.node = states->finish.node;
    StatePlace_decrement(&place);
    return *place.current;
}

/* The names of the numbers go in tens. No callers. */
const char *StateStack_currentName(StateStack *self)
{
    switch (StateStack_current(self)->number) {
    case 2: return "STATE_0";
    case 3: return "STATE_10";
    case 4: return "STATE_20";
    case 5: return "STATE_30";
    case 6: return "STATE_40";
    case 7: return "STATE_50";
    case 8: return "STATE_60";
    case 9: return "STATE_70";
    case 10: return "STATE_80";
    case 11: return "STATE_90";
    case 12: return "STATE_100";
    case 13: return "STATE_110";
    case 14: return "STATE_120";
    case 15: return "STATE_130";
    case 16: return "STATE_140";
    case 17: return "STATE_150";
    case 18: return "STATE_160";
    case 19: return "STATE_170";
    case 20: return "STATE_180";
    case 21: return "STATE_190";
    default: return "STATE_UNKNOWN";
    }
}

}

/* An allocator with an end of its own, as the compiler expands it into text_split. */
struct EndingAllocator {
    EndingAllocator() throw() {}
    EndingAllocator(const EndingAllocator &) throw() {}
    ~EndingAllocator() throw() { allocator_destruct_Char(this); }
};

/* The part that text_split is collecting. */
struct GrowingText {
    char *letters;

    GrowingText() : letters(D_00772900.share()) {}
    GrowingText(const GrowingText &);       /* not used, but with it the compiler keeps the object in memory from the start */
    ~GrowingText() { release(getAllocator()); allocator_destruct_base_Char(this); }
    void release(const EndingAllocator &a) { memory()->release(&a); }
    EndingAllocator getAllocator() const { return *(const EndingAllocator *)this; }
    StringMemory *memory() const { return (StringMemory *)letters - 1; }
    u32 size() const { return memory()->length; }
    char *end() const { return letters + size(); }
    void add(char letter) { string_replaceRepeatedChar((String *)this, end(), end(), 1, letter); }
    void clear() { string_M_mutate((String *)this, 0, size(), 0); }
    operator const String &() const { return *(const String *)this; }
};

static inline void unshare(String &text) { if (text.memory()->otherUsers >= 0) string_M_leak_hard(&text); }
static inline char *beginOf(String &text) { unshare(text); return text.letters; }
static inline char *endOf(String &text) { unshare(text); return text.letters + text.size(); }

template <class T> struct NoData {
    NoData() throw() {}
    NoData(const NoData &) throw() {}
    ~NoData() throw() {}
};

/* The vector while it is filled. */
struct GrowingPartsBase {
    String *first, *last, *limit;
    GrowingPartsBase(const NoData<String> &) : first(0), last(0), limit(0) {}
};
struct GrowingParts : GrowingPartsBase {
    explicit GrowingParts(const NoData<String> &a = NoData<String>()) : GrowingPartsBase(a) {}
    PartPlace end() { return PartPlace(last); }
    void add(const String &part)
    {
        if (last != limit) {
            makeCopy(last, part);
            ++last;
        } else
            _ZNSt6vectorISsSaISsEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPSsS1_EERKSs((TextParts *)this, end(), part);
    }
};

extern "C" {

/* text_split of the header, with the type of the result that has the functions. */
GrowingParts text_split_vector(String &text, u8 separator) __asm__("text_split");
GrowingParts text_split_vector(String &text, u8 separator)
{
    GrowingParts parts;
    GrowingText part;
    for (char *letter = beginOf(text); letter != endOf(text); ++letter) {
        if (*letter == separator) {
            parts.add(part);
            part.clear();
        } else
            part.add(*letter);
    }
    if (!(part.size() == 0))
        vector_pushBack_String((TextParts *)&parts, part);
    return parts;
}

}

/* The letter at a place, with the check of std::string::at. */
static inline char letterAt(const String *text, u32 i)
{
    if (i >= text->size())
        _ZSt20__throw_out_of_rangePKc("basic_string::at");
    string_M_leak(text);
    return text->letters[i];
}

extern "C" {

s32 text_toNumber(String *text)
{
    u32 number = 0;
    u32 i;
    u32 power = 1;
    if (text->memory()->otherUsers >= 0)
        string_M_leak_hard(text);
    char *first = text->letters;
    if (((StringMemory *)first - 1)->otherUsers >= 0)
        string_M_leak_hard(text);
    reverseLetters(first, text->letters + text->size(), 0);
    for (i = 0; i < text->size(); ++i) {
        if (letterAt(text, i) >= '0' && letterAt(text, i) <= '9') {
            number += power * (letterAt(text, i) - '0');
            power *= 10;
        }
    }
    return number;
}

}

/* A string with replace and find of the library. */
struct EditedText : String {
    u32 greatestLength() const { return D_0072BFB0; }
    LetterPlace begin() const { return LetterPlace(letters); }
    LetterPlace checked(u32 place) const
    {
        if (place > size())
            _ZSt20__throw_out_of_rangePKc("basic_string::_M_check");
        return begin() + place;
    }
    LetterPlace endOfPart(u32 place, u32 length) const
    {
        bool isInside = length < size() - place;
        u32 rest = isInside ? length : size() - place;
        return begin() + place + rest;
    }
    String &replace(LetterPlace from, LetterPlace to, const char *first, const char *last)
    {
        return string_M_replace_constCharRange(this, from, to, first, last, 0);
    }
    /* matching device: always_inline, the body stands in the caller. */
    __attribute__((always_inline)) String &replace(u32 place, u32 oldLength, const char *text, u32 length)
    {
        const u32 all = size();
        if (place > all)
            _ZSt20__throw_out_of_rangePKc("basic_string::replace");
        if (all - oldLength > greatestLength() - length)
            _ZSt20__throw_length_errorPKc("basic_string::replace");
        const bool isInside = oldLength < all - place;
        const u32 replaced = isInside ? oldLength : all - place;
        if (memory()->otherUsers > 0 || isBefore<const char *>()(text, letters)
            || isBefore<const char *>()(letters + all, text))
            return string_M_replace_safe_constCharRange_places(this, begin() + place, begin() + place + replaced, text, text + length);
        else
            return this->replace(checked(place), endOfPart(place, oldLength), text, text + length);
    }
    String &replace(u32 place, u32 oldLength, const String &text) { return replace(place, oldLength, text.letters, text.size()); }
    u32 find(const String &text, u32 place) const { return string_findCharsN(this, text.letters, place, text.size()); }
};

extern "C" {

String text_replaceAll(String &original, const String &from, const String &to)
{
    EditedText &text = (EditedText &)original;
    u32 start = 0, place;
    while ((place = text.find(from, start)) != (u32)-1) {
        text.replace(place, from.size(), to);
        start = place + to.size();
    }
    return text;
}

}

static inline void addLetter(String *text, char letter)
{
    string_replaceRepeatedChar(text, text->letters + text->size(), text->letters + text->size(), 1, letter);
}

extern "C" {

String text_toUpper(const String &text)
{
    String result;
    for (u32 i = 0; i < text.size(); i++) {
        if (islower(letterAt(&text, i)))
            addLetter(&result, toupper(letterAt(&text, i)));
        else
            addLetter(&result, letterAt(&text, i));
    }
    return result;
}

String text_toLower(const String &text)
{
    String result;
    for (u32 i = 0; i < text.size(); i++) {
        if (isupper(letterAt(&text, i)))
            addLetter(&result, tolower(letterAt(&text, i)));
        else
            addLetter(&result, letterAt(&text, i));
    }
    return result;
}

/* Written by the compiler. */
void textTools_initStatics(s32 isStart, s32 priority)
{
    s32 isOther = priority ^ 0xFFFF;
    if ((isOther | (isStart ^ 1)) == 0)
        std_ios_base_Init_construct(&textTools_streams);
    if ((isOther | isStart) == 0)
        std_ios_base_Init_destruct(&textTools_streams);
}

void textTools_runInitStatics() { textTools_initStatics(1, 0xFFFF); }
void textTools_destroyStatics() { textTools_initStatics(0, 0xFFFF); }

}
