// stageSounds_loadForArea: splits a 32-byte name into a stem and a variant at '_', refreshes the current selection, then maps the
// variant to a suffixed key and switches the active entry of the table at D_00744D18. String and container shapes
// follow GCC 3.2 libstdc++. Names are inferred from the calls.
#include "common.h"
#include "name_compare.h"

/* The allocator lifetime and string representation follow the constructor and release calls. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep {
    u32 len, cap;
    s32 ref;
    bool shared() const { return ref > 0; }
    char *data() { return (char *)(this + 1); }
    char *copy() { ref++; return data(); }
};
struct Str;

extern "C" {
extern Rep D_00772900;
extern const u32 D_0072BFB0;
extern const char D_0072BFB4;
extern const char D_00714680[], D_007147C0[];
u32 strlen(const char *) throw();
void *memcpy(void *, const void *, u32) throw();
void *memmove(void *, const void *, u32) throw();
void free(void *) throw();
void _ZSt20__throw_length_errorPKc(const char *) throw();
void _ZSt20__throw_out_of_rangePKc(const char *) throw();
void string_constructWithCString(Str *, const char *, const Alloc &) throw();
void string_constructCopy(Str *, const Str &) throw();
void string_Rep_M_dispose(Rep *, const Alloc &) throw();
void allocator_destruct_Char(const Alloc *) throw();
void allocator_destruct_base_Char(Str *) throw();
void string_destruct(Str *) throw();
Str &string_assign(Str *, const Str &) throw();
Str &string_assignCharsN(Str *, const char *, u32) throw();
Str &string_M_replace_safe_constCharRange(Str *, char *, char *, const char *, const char *) throw();
s32 string_compare(const Str *, const Str &) throw();
}

struct Less { bool operator()(const char *a, const char *b) const { return a < b; } };

struct Str {
    char *p;
    Str()
    {
        Alloc a;
        p = D_00772900.copy();
        allocator_destruct_Char(&a);
    }
    Str(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, a); }
    Str(const Str &s) { string_constructCopy(this, s); }
    ~Str()
    {
        Alloc a;
        string_Rep_M_dispose(rep(), a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    const char *c_str() const
    {
        const char &zero = D_0072BFB4;
        p[size()] = zero;
        return p;
    }
    Str &operator=(const Str &s) { return string_assign(this, s); }
    Str &operator=(const char *s) { return assign(s, strlen(s)); }
    Str &operator+=(const char *s) { return string_assignCharsN(this, s, strlen(s)); }
    /* matching device: keep the in-place assignment in the caller. */
    __attribute__((always_inline)) Str &assign(const char *s, u32 n)
    {
        if (n > D_0072BFB0)
            _ZSt20__throw_length_errorPKc(D_00714680);
        if (rep()->shared() || Less()(s, p) || Less()(p + size(), s))
            /* matching device: add the length first for the operand order of the end pointer. */
            return string_M_replace_safe_constCharRange(this, p, p + size(), s, (const char *)(n + (u32)s));
        const u32 pos = s - p;
        if (pos >= n)
            memcpy(p, s, n);
        else if (pos)
            memmove(p, s, n);
        rep()->len = n;
        p[n] = D_0072BFB4;
        return *this;
    }
} __attribute__((aligned(16)));

inline bool operator==(const Str &a, const Str &b) { return string_compare(&a, b) == 0; }
inline bool operator!=(const Str &a, const Str &b) { return string_compare(&a, b) != 0; }

/* One-word vector element: the string without its automatic alignment. */
struct Item { char *p; };

struct Parts {
    Item *first, *last, *limit;
    u32 size() const { return last - first; }
    Str &at(u32 n)
    {
        if (n >= size())
            _ZSt20__throw_out_of_rangePKc(D_007147C0);
        return (Str &)first[n];
    }
    static void release(Item *items, s32 count)
    {
        if (count)
            free(items);
    }
    ~Parts()
    {
        Item *end = last;
        for (Item *i = first; i != end; ++i)
            string_destruct((Str *)i);
        release(first, limit - first);
    }
};

struct Name {
    s128 a, b;
    bool operator==(const Name &o) const;
};

inline bool Name::operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }

/* Partial map and entry layouts inferred from the lookup and activation calls. */
struct Entry {
    char *name;
    u8 pad4[0xC];
    bool active;
};
struct Iter {
    void *node;
    Iter(void *n) : node(n) {}
    Iter(const Iter &i) : node(i.node) {}
};
struct Map {
    void *header;
    Iter end() { return Iter(header); }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.node != b.node; }

extern "C" {
extern const char D_00714660[], D_00714670[], D_00714698[], D_007146A0[], D_007146B0[], D_007146B8[];
extern const char D_007146C8[], D_007146D0[], D_007146E0[], D_007146E8[], D_007146F8[], D_00714700[];
extern const char D_00714710[], D_00714718[], D_00714728[], D_00714738[], D_00714748[], D_00714758[];
extern const char D_00714768[], D_00714770[], D_00714780[], D_00714790[], D_00714798[], D_007147A0[];
extern const char D_007147A8[], D_007147B0[];
extern void *D_00697D4C;
extern Map D_00744D18;
extern Str D_00744D48, D_00744D68;
Name Octaword_fromText(const char *) throw();
Parts text_split(Str, s32) throw();
void soundFilter_restartFrameCount() throw();
void areaSounds_unload() throw();
void areaSounds_load(Str) throw();
void loadedMusicBanks_clear() throw();
void Sg2Slot_keyOffAll() throw();
Iter tree_find_SoundResourceSlot(Map *, const Str &) throw();
Entry *&map_get_SoundResourceSlot(Map *, const Str &) throw();
void SoundEffectManager_removeResource(void *, const char *) throw();
void SoundResourceSlot_load(Entry *, s32, s32) throw();
void stageSounds_loadForArea(Name name);
}

static inline void Stop(Entry *entry)
{
    entry->active = false;
    SoundEffectManager_removeResource(D_00697D4C, ((Str *)entry)->c_str());
}

void stageSounds_loadForArea(Name name)
{
    Str stem;
    Str variant;
    soundFilter_restartFrameCount();
    if (name == Octaword_fromText(D_00714660)) {
        stem = D_00714670;
        variant = Str((const char *)&name);
    } else {
        stem = Str((const char *)&name);
        variant = text_split(stem, '_').at(0);
    }
    if (D_00744D68 != variant)
        areaSounds_unload();
    areaSounds_load(stem);
    loadedMusicBanks_clear();
    if (D_00744D68 != variant) {
        Sg2Slot_keyOffAll();
        Str key(variant);
        if (variant == Str(D_00714698))
            key += D_007146A0;
        else if (variant == Str(D_007146B0))
            key += D_007146B8;
        else if (variant == Str(D_007146C8))
            key += D_007146D0;
        else if (variant == Str(D_007146E0))
            key += D_007146E8;
        else if (variant == Str(D_007146F8))
            key += D_00714700;
        else if (variant == Str(D_00714710))
            key += D_00714718;
        else if (variant == Str(D_00714728))
            key += D_00714738;
        else if (variant == Str(D_00714748))
            key += D_00714758;
        else if (variant == Str(D_00714768))
            key += D_00714770;
        else if (variant == Str(D_00714780))
            key += D_00714770;
        else if (variant == Str(D_00714790))
            key += D_00714798;
        else if (variant == Str(D_007147A0))
            key += D_007147A0;
        else if (variant == Str(D_007147A8))
            key += D_007147B0;

        if (tree_find_SoundResourceSlot(&D_00744D18, key) != D_00744D18.end()) {
            if (D_00744D48.size() != 0)
                Stop(map_get_SoundResourceSlot(&D_00744D18, D_00744D48));
            D_00744D48 = key;
            SoundResourceSlot_load(map_get_SoundResourceSlot(&D_00744D18, key), 0, 0);
        } else if (D_00744D48.size() != 0) {
            Stop(map_get_SoundResourceSlot(&D_00744D18, D_00744D48));
        }
        D_00744D68 = variant;
    }
}
