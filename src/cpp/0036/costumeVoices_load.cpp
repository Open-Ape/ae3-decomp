#include "common.h"

/* The allocator lifetime and string representation follow the constructor
 * and release calls. Each temporary is aligned to a quadword. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap; s32 ref; };
struct String;

extern "C" {
void string_constructWithCString(String *, const char *, const Alloc *) throw();
void string_Rep_M_dispose(Rep *, Alloc *) throw();
void allocator_destruct_Char(Alloc *) throw();
void allocator_destruct_base_Char(String *) throw();
String &string_assign(String *, const String &) throw();
extern char D_0072BFB4;
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose(rep(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    Rep *rep() const { return (Rep *)p - 1; }
    const char *c_str() const
    {
        const char &zero = D_0072BFB4;
        p[rep()->len] = zero;
        return p;
    }
    String &operator=(const String &s) { return string_assign(this, s); }
} __attribute__((aligned(16)));

String operator+(const String &, const String &) throw() __asm__("string_concat");

/* Partial map and entry layouts inferred from the lookup and activation calls. */
struct Entry {
    String name;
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
extern s32 playerStatus;
extern char D_00714990[], D_00714998[], D_007149A0[];
extern void *D_00697D4C;
extern Map D_00744D38;
extern String D_00744D60;
Iter tree_find_SoundResourceSlot(Map *, const String &) throw();
Entry *&map_get_SoundResourceSlot(Map *, const String &) throw();
void SoundEffectManager_removeResource(void *, const char *) throw();
void SoundResourceSlot_load(Entry *, s32, s32) throw();

/* Loads the voices of the boy or the girl for a costume and drops the voices of the costume before. */
void costumeVoices_load(const char *stem)
{
    String key = String(stem) + String(D_00714990);
    if (playerStatus == 0)
        key = key + String(D_00714998);
    else if (playerStatus == 1)
        key = key + String(D_007149A0);

    if (tree_find_SoundResourceSlot(&D_00744D38, key) != D_00744D38.end()) {
        if (D_00744D60.rep()->len != 0) {
            Entry *old = map_get_SoundResourceSlot(&D_00744D38, D_00744D60);
            old->active = false;
            SoundEffectManager_removeResource(D_00697D4C, old->name.c_str());
        }
        SoundResourceSlot_load(map_get_SoundResourceSlot(&D_00744D38, key), 1, 1);
        D_00744D60 = key;
    }
}
}
