#include "common.h"

namespace {
/* Inferred from the string length at data - 12 and the four-byte vector stride. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { u32 length, capacity; s32 refs; };
struct Str;
extern "C" {
extern const char D_00713F80[];
extern const char D_0072BFB4;
extern Rep D_00772900;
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
    Str() {
        Alloc a;
        ++D_00772900.refs;
        data = (char *)(&D_00772900 + 1);
        func_00626C70(&a);
    }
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
            func_004159F8(D_00713F80);
        return first[i];
    }
    ~Parts() {
        func_004C59CC(first, last, 0);
        func_004C5AFC(first, limit - first);
    }
};
extern "C" Parts func_001F28C4(Str, s32) throw();

/* Inferred from the handle, active flag and parameter passed to the sound calls. */
struct Sound {
    u8 pad[0x30];
    s32 handle;
    u8 active;
    u8 gap[3];
    s32 parameter;
};

extern "C" {
extern const char D_00713F88[], D_00713F90[];
s32 func_0035E404(const char *) throw();
s32 func_0035E474(u32) throw();
s32 func_0035E4AC(u32) throw();
s32 func_0035E5FC(u32, s32) throw();
s32 func_0035E638(u32, s32) throw();
s32 func_0035E678(u32, s32) throw();
void func_0035EA90(void *) throw();
}
}

extern "C" s32 func_0035EE48(Sound *self, const char *input)
{
    Str text(input);
    Parts parts = func_001F28C4(text, '%');
    Str key;
    if (parts.size() > 1)
        key = parts.at(1);

    if (key.equals(Str(D_00713F88))) {
        if (self->active) {
            func_0035E638(self->handle, 1);
            if (!func_0035E474(self->handle))
                return 0;
        }
        s32 handle = func_0035E404(parts.at(2).c_str());
        if (handle != -1) {
            self->handle = handle;
            self->active = 1;
            func_0035E4AC(handle);
            func_0035E5FC(self->handle, 0);
            func_0035E678(self->handle, self->parameter);
            return 1;
        }
        return 0;
    } else if (key == Str(D_00713F90)) {
        func_0035EA90(self);
    }
    return 1;
}
