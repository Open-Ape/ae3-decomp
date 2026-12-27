/*
 * Variables with names, and their form as text for the saved games (see the header). The functions that write get out = 0 when
 * only the length is wanted; the functions that read return where they have stopped, or 0 if the text is wrong.
 */
#include "game/system/variables.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Doublewords __attribute__((vector_size(16)));

extern "C" {
void *_Znwj(u32 bytes);
void _ZdlPv(void *memory);

const char *readName(const char *text, simd::Octaword *out);
s32 VariableStore_read(VariableStore *self, const char *text);

void VariableStore_construct(VariableStore *self);
void VariableStore_destructTexts(NameMap *texts);
void VariableStore_destructNumberPool(MemoryPool *numbers);
void VariableStore_destructTextPool(MemoryPool *texts);

/* Copies a text without its end. Returns the number of characters. */
s32 writeText(char *out, const char *text)
{
    s32 count = 0;
    u8 c = *text;
    while (c) {
        ++text;
        if (out)
            *out++ = c;
        count++;
        /* matching device: read the next character here. */
        asm volatile("" ::: "memory");
        c = *text;
    }
    return count;
}

/* Writes a number in hexadecimal digits without zeros in front. Returns the number of digits. */
s32 writeHex(char *out, u32 number)
{
    u32 rest = number;
    s32 digits = 0;
    while (number) {
        number >>= 4;
        digits++;
    }
    number = rest;
    if (!digits)
        digits++;
    if (out) {
        s32 i = digits;
        out += digits;
        if (i > 0) {
            do {
                *--out = "0123456789abcdef"[number & 15];
                number >>= 4;
                i--;
            } while (i);
        }
    }
    return digits;
}

/* Writes the line of a number. */
s32 writeNumberLine(char *out, const char *name, u32 value)
{
    s32 count = writeText(out, name);
    out = (out != 0) ? (out + count) : out;
    s32 size = count + 1;
    if (out != 0)
        *out++ = ' ';
    count = writeHex(out, value);
    size += count;
    out = (out != 0) ? &out[count] : out;
    size += 1;
    if (out != 0) {
        if (size)
            *out = '\n';
        else
            *out = '\n';
    }
    return size;
}

static inline u32 word0(Words v)
{
    u32 word;
    asm("sll %0,%1,0" : "=r"(word) : "r"(v));
    return word;
}
static inline u32 word1(Words v) { return word0((Words)__builtin_mips5900_prot3w(v)); }
static inline Words upperHalf(Words v) { return (Words)__builtin_mips5900_pcpyud((Doublewords)v, (Doublewords)(s128)0); }
static inline u32 word2(Words v) { return word0(upperHalf(v)); }
static inline u32 word3(Words v) { return word1(upperHalf(v)); }

/* A space and a number. */
#define WRITE_WORD(value) \
    if (out) \
        *out++ = ' '; \
    size++; \
    count = writeHex(out, value); \
    if (out) \
        out += count; \
    size += count;

/* Writes the line of a text. */
s32 writeTextLine(char *out, const char *name, const simd::Octaword *value)
{
    s32 count;
    s32 size = writeText(out, name);
    if (out)
        out += size;
    for (s32 i = 0; i < 2; i++) {
        Words half = i == 0 ? (Words)value->lo : (Words)value->hi;
        WRITE_WORD(word0(half))
        WRITE_WORD(word1(half))
        WRITE_WORD(word2(half))
        WRITE_WORD(word3(half))
    }
    if (out)
        *out = '\n';
    return ++size;
}

static inline bool isSpace(char c)
{
    bool result = false;
    if (c == ' ' || c == '\t' || c == '\n')
        result = true;
    return result;
}

static inline const char *skipSpaces(const char *text)
{
    while (isSpace(*text))
        ++text;
    return text;
}

/* matching device: isSpace for a character that is an int. */
static inline bool isSpaceInt(s32 c)
{
    bool result = false;
    if (c == ' ' || c == '\t' || c == '\n')
        result = true;
    return result;
}

static inline bool isSeparator(s32 c)
{
    /* matching device: the answer goes from t3 to t7 before it is tested. */
    register bool space asm("t3") = isSpaceInt(c);
    register s32 answer asm("t7") = (u8)space;
    return answer;
}

/* The number of words up to the end of the line. Empty lines in front of it are skipped. */
s32 countWords(const char *text)
{
    while (isSpaceInt(*text))
        ++text;

    /* matching device: read the first character of the first word again. */
    asm volatile("" ::: "memory");
    s32 count = 0;
    if (*text) {
        /* matching device: the character as it is in t5, and with its sign in t4. */
        register s32 c asm("t5");
        register s8 letter asm("t4");
        do {
            while (!isSpaceInt(*text))
                ++text;
            ++count;
            while ((c = *(const u8 *)text, letter = (s8)c, isSeparator(letter))) {
                if (letter == '\n')
                    return count;
                ++text;
            }
        } while (c);
    }
    return count;
}

/* Reads a number in hexadecimal digits, small or capital letters. */
const char *readHex(const char *text, u32 *out)
{
    u32 value = 0;
    text = skipSpaces(text);
    while (!isSpace(*text)) {
        char c = *text;
        if (c >= '0' && c <= '9')
            value = (value << 4) + (c - '0');
        else if (c >= 'a' && c <= 'f')
            value = (value << 4) + (c - 'a') + 10;
        else if (c >= 'A' && c <= 'F')
            value = (value << 4) + (c - 'A') + 10;
        else if (!c)
            break;
        else
            return 0;
        text++;
    }
    *out = value;
    return text;
}

static inline Words pack(u32 low, u32 high)
{
    Words pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline simd::Octaword octaword(Words lo, Words hi)
{
    simd::Octaword value;
    value.lo = (u128)lo;
    value.hi = (u128)hi;
    return value;
}

/* Reads the line of a text. */
const char *readTextLine(const char *text, simd::Octaword *name, simd::Octaword *value)
{
    Words halves[2];
    text = readName(text, name);
    if (!text)
        return 0;
    for (s32 i = 0; i < 2; ++i) {
        u32 x, y, z, w;
        if (!(text = readHex(text, &x)) || !(text = readHex(text, &y)) || !(text = readHex(text, &z)) ||
            !(text = readHex(text, &w)))
            goto wrong;
        Words low = pack(x, y);
        Words high = pack(z, w);
        halves[i] = __builtin_mips5900_ppacw(high, low);
    }
    simd::Octaword result;
    result.lo = (u128)halves[0];
    result.hi = (u128)halves[1];
    *value = result;
    return text;
wrong:
    return 0;
}

const char *readNumberLine(const char *text, simd::Octaword *name, u32 *value)
{
    text = readName(text, name);
    if (text)
        return readHex(text, value);
    return 0;
}
}

/* Writes the numbers of a store. */
struct NumberWriter : NameMapValueVisitor<s32> {
    char *out;                  /* 0x4: goes on with each line; stays 0 if only the length is wanted */
    s32 size;                   /* 0x8: bytes of all lines */

    virtual void visitValue(const simd::Octaword &name, s32 &value);
};

/* Writes the texts of a store. */
struct TextWriter : NameMapValueVisitor<simd::Octaword> {
    char *out;                  /* 0x4 */
    s32 size;                   /* 0x8 */

    virtual void visitValue(const simd::Octaword &name, simd::Octaword &value);
};

extern "C" {

/*
 * A NumberWriter or a TextWriter as a plain object.
 * matching device: with the classes themselves the compiler sees that their destructors do nothing. Retail calls the destructor of
 * the base class.
 */
struct Writer {
    const void **vtable;
    char *out;
    s32 size;
};

extern const void *NumberWriter_vtable[], *NumberVisitor_vtable[], *TextWriter_vtable[], *TextVisitor_vtable[];
void NameMapVisitor_destruct_base(NameMapVisitor *self);

s32 VariableStore_write(VariableStore *self, char *to)
{
    Writer numbers, texts;
    char *out = to;
    numbers.vtable = NumberWriter_vtable;
    numbers.out = out;
    numbers.size = 0;
    NameMap_forEach(&self->numbers, (NameMapVisitor *)&numbers);
    s32 size = numbers.size;
    if (out)
        out += size;
    /* matching device: keep the place in `out` across the calls. */
    asm("" : "+r"(out));
    texts.vtable = TextWriter_vtable;
    texts.out = out;
    texts.size = 0;
    NameMap_forEach(&self->texts, (NameMapVisitor *)&texts);
    size += texts.size;
    size++;
    if (out && (out += texts.size))
        *out = 0;
    texts.vtable = TextVisitor_vtable;
    NameMapVisitor_destruct_base((NameMapVisitor *)&texts);
    numbers.vtable = NumberVisitor_vtable;
    NameMapVisitor_destruct_base((NameMapVisitor *)&numbers);
    return size;
}

/*
 * Reads the lines of a text: 2 words are a number, 9 words a text; a line with another number of words is an error. Empty lines are
 * skipped.
 */
s32 VariableStore_read(VariableStore *self, const char *text)
{
    simd::Octaword name, value;
    u32 number;
    const char *at = text;
    while (*at != 0) {
        s32 words = countWords(at);
        if (words == 2) {
            at = readNumberLine(at, &name, &number);
            u32 copy = number;
            u32 *variable = (u32 *)NameMap_find(&self->numbers, &name);
            if (variable) {
                *variable = copy;
            } else {
                variable = (u32 *)MemoryPool_allocate(&self->numberPool);
                *variable = copy;
                NameMap_add(&self->numbers, &name, variable);
            }
        } else if (words == 9) {
            at = readTextLine(at, &name, &value);
            simd::Octaword *variable = (simd::Octaword *)NameMap_find(&self->texts, &name);
            if (variable) {
                *variable = value;
            } else {
                variable = (simd::Octaword *)MemoryPool_allocate(&self->textPool);
                *variable = value;
                NameMap_add(&self->texts, &name, variable);
            }
        } else {
            return -1;
        }
        at = skipSpaces(at);
    }
    at++;
    return at - text;
}

void Variables_construct_base(Variables *self)
{
    VariableStore *store = (VariableStore *)_Znwj(sizeof(VariableStore));
    VariableStore_construct(store);
    self->store = store;
}

void Variables_construct(Variables *self)
{
    VariableStore *store = (VariableStore *)_Znwj(sizeof(VariableStore));
    VariableStore_construct(store);
    self->store = store;
}

void Variables_destruct_base(Variables *self)
{
    VariableStore *store = self->store;
    if (store != 0) {
        MemoryPool_destruct(&store->textPool);
        MemoryPool_destruct(&store->numberPool);
        VariableStore_destructTexts(&store->texts);
        NameMap_destruct(&store->numbers);
        _ZdlPv(store);
    }
}

void Variables_destruct(Variables *self)
{
    VariableStore *store = self->store;
    if (store != 0) {
        VariableStore_destructTextPool(&store->textPool);
        VariableStore_destructNumberPool(&store->numberPool);
        VariableStore_destructTexts(&store->texts);
        NameMap_destruct(&store->numbers);
        _ZdlPv(store);
    }
}

void Variables_clear(Variables *self)
{
    VariableStore *store = self->store;
    MemoryPool_deleteBlocks(&store->numberPool);
    NameMap_clear(&store->numbers);
    MemoryPool_deleteBlocks(&store->textPool);
    NameMap_clear(&store->texts);
}

s32 Variables_write(Variables *self, char *out)
{
    return VariableStore_write(self->store, out);
}

s32 Variables_read(Variables *self, const char *text)
{
    return VariableStore_read(self->store, text);
}

s32 Variables_getNumber(Variables *self, const simd::Octaword *name)
{
    s32 *variable = (s32 *)NameMap_find(&self->store->numbers, name);
    s32 value = 0;
    if (variable != 0)
        value = *variable;
    return value;
}

void Variables_setNumber(Variables *self, const simd::Octaword *name, s32 value)
{
    VariableStore *store = self->store;
    s32 *variable = (s32 *)NameMap_find(&store->numbers, name);
    if (variable != 0) {
        *variable = value;
        return;
    }
    variable = (s32 *)MemoryPool_allocate(&store->numberPool);
    *variable = value;
    NameMap_add(&store->numbers, name, variable);
}

static inline simd::Octaword emptyText()
{
    simd::Octaword text;
    text.lo = 0;
    text.hi = 0;
    return text;
}

simd::Octaword Variables_getText(Variables *self, const simd::Octaword *name)
{
    simd::Octaword *variable = (simd::Octaword *)NameMap_find(&self->store->texts, name);
    if (variable != 0)
        return *variable;
    return emptyText();
}

void Variables_setText(Variables *self, const simd::Octaword *name, const simd::Octaword *value)
{
    VariableStore *store = self->store;
    simd::Octaword *variable = (simd::Octaword *)NameMap_find(&store->texts, name);
    if (variable != 0) {
        *variable = *value;
        return;
    }
    variable = (simd::Octaword *)MemoryPool_allocate(&store->textPool);
    *variable = *value;
    NameMap_add(&store->texts, name, variable);
}

}

void NumberWriter::visitValue(const simd::Octaword &name, s32 &value)
{
    s32 count = writeNumberLine(out, (const char *)&name, value);
    if (out)
        out += count;
    size += count;
}

void TextWriter::visitValue(const simd::Octaword &name, simd::Octaword &value)
{
    s32 count = writeTextLine(out, (const char *)&name, &value);
    if (out)
        out += count;
    size += count;
}

extern "C" {

/* The inline functions of this file. */

/* matching device: an object with a destructor keeps the last call of a function a call. */
struct Frame {
    ~Frame() {}
};

void VariableStore_destructTexts(NameMap *texts)
{
    Frame frame;
    NameMap_destruct(texts);
}

void VariableStore_construct(VariableStore *self)
{
    NameMap_construct(&self->numbers);
    NameMap_construct(&self->texts);
    MemoryPool_construct(&self->numberPool, sizeof(s32), 8, MemoryPool::HEAP_NEW);
    MemoryPool_construct(&self->textPool, sizeof(simd::Octaword), 8, MemoryPool::HEAP_NEW);
}

void VariableStore_destructNumberPool(MemoryPool *numbers)
{
    Frame frame;
    MemoryPool_destruct(numbers);
}

void VariableStore_destructTextPool(MemoryPool *texts)
{
    Frame frame;
    MemoryPool_destruct(texts);
}
}
