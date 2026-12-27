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
void std_throw_out_of_range(const char *) throw();
void string_constructWithCString(Str *, const char *, const Alloc &) throw();
void string_constructCopy(Str *, const Str *) throw();
void string_Rep_M_dispose(Rep *, const Alloc &) throw();
void allocator_destruct_Char(const Alloc *) throw();
void allocator_destruct_base_Char(Str *) throw();
Str *string_assign(Str *, const Str &) throw();
s32 string_compare(const Str *, const Str *) throw();
s32 memcmp(const void *, const void *, u32) throw();
void vector_destroyPointers_String(Str *, Str *, s32) throw();
void StringVector_free(Str *, s32) throw();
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
        allocator_destruct_Char(&a);
    }
    Str(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, a); }
    Str(const Str &s) { string_constructCopy(this, &s); }
    Rep *rep() const { return (Rep *)data - 1; }
    ~Str() {
        Alloc a;
        string_Rep_M_dispose(rep(), a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    Str &operator=(const Str &s) { string_assign(this, s); return *this; }
    const char *c_str() const {
        data[rep()->length] = D_0072BFB4;
        return data;
    }
    bool operator==(const Str &s) const { return string_compare(this, &s) == 0; }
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
            std_throw_out_of_range(D_00713F80);
        return first[i];
    }
    ~Parts() {
        vector_destroyPointers_String(first, last, 0);
        StringVector_free(first, limit - first);
    }
};
extern "C" Parts text_split(Str, s32) throw();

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
s32 SoundStream_open(const char *) throw();
s32 SoundStream_close(u32) throw();
s32 SoundStream_play(u32) throw();
s32 SoundStream_setLoop(u32, s32) throw();
s32 SoundStream_stop(u32, s32) throw();
s32 SoundStream_setVolume(u32, s32) throw();
void StreamTagHandler_stop(void *) throw();
}
}

/* Carries out the tag stream in a text: plays the named file or stops it; 0 if the text must wait and try again. */
extern "C" s32 StreamTagHandler_run(Sound *self, const char *input)
{
    Str text(input);
    Parts parts = text_split(text, '%');
    Str key;
    if (parts.size() > 1)
        key = parts.at(1);

    if (key.equals(Str(D_00713F88))) {
        if (self->active) {
            SoundStream_stop(self->handle, 1);
            if (!SoundStream_close(self->handle))
                return 0;
        }
        s32 handle = SoundStream_open(parts.at(2).c_str());
        if (handle != -1) {
            self->handle = handle;
            self->active = 1;
            SoundStream_play(handle);
            SoundStream_setLoop(self->handle, 0);
            SoundStream_setVolume(self->handle, self->parameter);
            return 1;
        }
        return 0;
    } else if (key == Str(D_00713F90)) {
        StreamTagHandler_stop(self);
    }
    return 1;
}
