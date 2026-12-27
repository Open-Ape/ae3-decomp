#include "m2c_ee_packed.h"

namespace {
/* Inferred from the string length at data - 12 and the four-byte vector stride. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { u32 length, capacity; s32 refs; };
struct Str;
extern "C" {
extern const char D_0071CE10[];
extern const char D_0072BFB4;
void std_throw_out_of_range(const char *) throw();
void string_constructWithCString(Str *, const char *, const Alloc &) throw();
void string_constructCopy(Str *, const Str *) throw();
void string_Rep_M_dispose(Rep *, const Alloc &) throw();
void allocator_destruct_Char(const Alloc *) throw();
void allocator_destruct_base_Char(Str *) throw();
void vector_destroyPointers_String(Str *, Str *, s32) throw();
void StringVector_free(Str *, s32) throw();
}

struct Str {
    char *data;
    Str(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, a); }
    Str(const Str &s) { string_constructCopy(this, &s); }
    Rep *rep() const { return (Rep *)data - 1; }
    ~Str() {
        Alloc a;
        string_Rep_M_dispose(rep(), a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    const char *c_str() const {
        data[rep()->length] = D_0072BFB4;
        return data;
    }
};

/* matching device: iterator subtraction keeps the size test at the loop head. */
struct Iter {
    const Str *p;
    explicit Iter(const Str *const &s) : p(s) {}
    const Str *const &base() const { return p; }
};
inline s32 operator-(const Iter &a, const Iter &b) { return a.base() - b.base(); }

struct Parts {
    Str *first, *last, *limit;
    Iter begin() const { return Iter(first); }
    Iter end() const { return Iter(last); }
    u32 size() const { return end() - begin(); }
    Str &operator[](u32 i) { return first[i]; }
    Str &at(u32 i) {
        if (i >= size())
            std_throw_out_of_range(D_0071CE10);
        return (*this)[i];
    }
    ~Parts() {
        vector_destroyPointers_String(first, last, 0);
        StringVector_free(first, limit - first);
    }
};
extern "C" Parts text_split(Str, s32) throw();

typedef long long v2di __attribute__((vector_size(16)));
struct Name { u128 lo, hi; };

extern "C" {
extern const char D_0071CE18[];
Name Octaword_fromText(const char *) throw();
s32 sscanf(const char *, const char *, ...) throw();
u128 simd_Vector_with(u128, s32, f32) throw();
}

struct Lane {
    u128 *const p;
    s32 index;
    Lane(u128 *v, s32 i) : p(v), index(i) {}

    void setInline(f32 value) const {
        v2di mask = (v2di)(u128)0xFFFFFFFF;
        v2di word;
        /* matching device: take only the low word of the scalar. */
        asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
        /* matching device: rotate the word and mask together after the shift delay. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(16 - index * 4));
        mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
        *p = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)*p, mask), word);
    }
    void setExternal(f32 value) const {
        u128 *v = p;
        *v = simd_Vector_with(*v, index, value);
    }
};

struct Vector {
    u128 q;
    Lane operator[](s32 i) { return Lane(&q, i); }
};

/* Inferred from the sixteen string pointers and the 64-byte output stride. */
struct Entry {
    Name name;
    Vector a, b;
};
struct Table {
    u8 pad[0x30];
    const char *lines[16];
    Entry entries[16];
};
}

/* Turns the sixteen texts of the table row into command words with up to eight numbers; called once when the list is
 * made. */
extern "C" void TrapBlut_parseLines(Table **table)
{
    for (s32 i = 0; i < 16; ++i) {
        Str text((*table)->lines[i]);
        Table *out = *table;
        Entry &entry = out->entries[i];
        Parts parts = text_split(text, ' ');
        if (parts.size() != 0) {
            if (parts.size() == 1) {
                Name name = Octaword_fromText(parts[0].c_str());
                out->entries[i].name.lo = name.lo;
                out->entries[i].b.q = out->entries[i].a.q = m2c_ee_vec4_bits(0, 0, 0, 0);
                out->entries[i].name.hi = name.hi;
            } else if (parts.size() > 1) {
                Parts values = text_split(parts.at(1), ',');
                Vector a, b;
                b.q = a.q = m2c_ee_vec4_bits(0, 0, 0, 0);
                for (u32 j = 0; j < values.size(); ++j) {
                    f32 value;
                    sscanf(values[j].c_str(), D_0071CE18, &value);
                    /* matching device: preserve a separate lane reference for each vector. */
                    j < 4 ? a[j].setInline(value) : b[j - 4].setExternal(value);
                }
                Name name = Octaword_fromText(parts.at(0).c_str());
                entry.name.lo = name.lo;
                entry.a = a;
                entry.b = b;
                entry.name.hi = name.hi;
            }
        }
    }
}
