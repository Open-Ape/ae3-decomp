#include "common.h"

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

/* Inferred from the allocation size, assignment at +0x10 and the two push calls. */
struct Item;
extern "C" {
extern const char D_006DB8C0[], D_006DB8C8[], D_006DB8D0[];
void *func_0041B800(u32) throw();
void func_001F0430(Item *, s32) throw();
void func_004CBD84(void *, Item *const &) throw();
}

struct Item {
#ifdef VERSION_SCPS_15096
    u8 pad[0x14];
#else
    u8 pad[0x10];
#endif
    Str name;
    void setName(const Str &s) { name = s; }
};

inline Item *create(s32 kind)
{
    Item *p = (Item *)func_0041B800(sizeof(Item));
    func_001F0430(p, kind);
    return p;
}
}

extern "C" void func_001E5068(u8 *self, const Str &text)
{
    Parts parts = func_001F28C4(text, ' ');
    Item *item = 0;
    if (parts.size() != 0) {
        if (parts.at(0).equals(Str(D_006DB8C0)))
            item = create(8);
        else if (parts.at(0) == Str(D_006DB8C8))
            item = create(6);
        else if (parts.at(0) == Str(D_006DB8D0))
            item = create(7);
    }
    Item *current = item;
    if (current) {
        if (parts.size() > 1) {
            Str &part = parts.at(1);
            current->setName(Str(part.c_str()));
        }
        Item **slot = &item;
#ifdef VERSION_SCPS_15096
        func_004CBD84(self + 0xC4, *slot);
#else
        func_004CBD84(self + 0xD0, *slot);
#endif
        func_004CBD84(self + 0x74, *slot);
    }
}
