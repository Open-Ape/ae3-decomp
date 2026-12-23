#include "text_panel.h"

namespace {
/* Inferred from the string length at data - 12 and the four-byte vector stride. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { u32 length, capacity; s32 refs; };
struct Str;
extern "C" {
extern const char D_006DB828[];
extern const char D_0072BFB4;
void func_004159F8(const char *) throw();
void func_00627128(Str *, const char *, const Alloc &) throw();
void func_00626FB0(Str *, const Str *) throw();
void func_00626D48(Rep *, const Alloc &) throw();
void func_00626C70(const Alloc *) throw();
void func_00626C68(Str *) throw();
Str *func_00627718(Str *, const Str &) throw();
s32 func_00627E60(const Str *, const Str *) throw();
s32 memcmp(const void *, const void *, u32) throw();
void func_004C59CC(Str *, Str *, s32) throw();
void func_004C5AFC(Str *, s32) throw();
}

inline const u32 &shorter(const u32 &a, const u32 &b)
{
    if (b < a)
        return b;
    return a;
}

struct Str {
    char *data;
    Str(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, a); }
    Str(const Str &s) { func_00626FB0(this, &s); }
    Rep *rep() const { return (Rep *)data - 1; }
    ~Str() {
        Alloc a;
        func_00626D48(rep(), a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    Str &operator=(const Str &s) { func_00627718(this, s); return *this; }
    const char *c_str() const {
        data[rep()->length] = D_0072BFB4;
        return data;
    }
    bool operator==(const Str &s) const { return func_00627E60(this, &s) == 0; }
    /* Only the first comparison is inlined in this caller. */
    bool equals(const Str &s) const {
        u32 a = rep()->length;
        u32 b = s.rep()->length;
        s32 result = memcmp(data, s.data, shorter(a, b));
        if (result == 0)
            result = a - b;
        return result == 0;
    }
};

struct Parts {
    Str *first, *last, *limit;
    u32 size() const { return last - first; }
    Str &at(u32 i) {
        if (i >= size())
            func_004159F8(D_006DB828);
        return first[i];
    }
    ~Parts() {
        func_004C59CC(first, last, 0);
        func_004C5AFC(first, limit - first);
    }
};
extern "C" Parts func_001F28C4(Str, s32) throw();

extern "C" {
extern const char D_006DB8C0[], D_006DB8C8[], D_006DB8D0[];
void *func_0041B800(u32) throw();
void func_001F0430(TextCommand *, s32) throw();
void func_004CBD84(CommandList *, TextCommand *const &) throw();
}

inline void setWord(TextCommand *command, const Str &s) { *(Str *)&command->word = s; }

inline TextCommand *create(s32 type)
{
    TextCommand *p = (TextCommand *)func_0041B800(sizeof(TextCommand));
    func_001F0430(p, type);
    return p;
}
}

/* Adds the command for a tag, which consists of a name and a word: <face word>, <tag word> or <3dc word>. */
extern "C" void func_001E5068(TextPanel *self, const Str &text)
{
    Parts parts = func_001F28C4(text, ' ');
    TextCommand *item = 0;
    if (parts.size() != 0) {
        if (parts.at(0).equals(Str(D_006DB8C0)))
            item = create(8);
        else if (parts.at(0) == Str(D_006DB8C8))
            item = create(6);
        else if (parts.at(0) == Str(D_006DB8D0))
            item = create(7);
    }
    TextCommand *current = item;
    if (current) {
        if (parts.size() > 1) {
            Str &part = parts.at(1);
            setWord(current, Str(part.c_str()));
        }
        TextCommand **slot = &item;
        func_004CBD84(&self->ownCommands, *slot);
        func_004CBD84(&self->commands, *slot);
    }
}
